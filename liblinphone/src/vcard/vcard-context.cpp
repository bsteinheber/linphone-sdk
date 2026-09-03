/*
 * Copyright (c) 2010-2023 Belledonne Communications SARL.
 *
 * This file is part of Liblinphone
 * (see https://gitlab.linphone.org/BC/public/liblinphone).
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as
 * published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "vcard-context.h"
#include "vcard.h"

// =============================================================================

using namespace std;

LINPHONE_BEGIN_NAMESPACE

#ifdef VCARD_ENABLED

VcardContext::VcardContext(bool useVCard3Grammar) {
	if (useVCard3Grammar) {
		lInfo() << "[vCard] Creating parser using 3.0 grammar (RFC 2425/2426)";
	} else {
		lInfo() << "[vCard] Creating parser using 4.0 grammar (RFC 6350/6358)";
	}
	mParser = shared_ptr<belcard::BelCardParser>(belcard::BelCardParser::getInstance(useVCard3Grammar));
}

VcardContext *VcardContext::clone() const {
	return nullptr;
}

// -----------------------------------------------------------------------------

// True if `line` (a single line of a raw vCard buffer, without its line
// terminator) starts an OFFICE property. OFFICE is not a valid vCard
// property in RFC 2425/2426 (vCard 3.0) nor RFC 6350 (vCard 4.0), so
// belcard's grammar has no rule for it and rejects the whole vCard outright
// if one is present - some real-world CardDAV sources emit it regardless.
static bool isOfficePropertyLine(const string &line) {
	return line.rfind("OFFICE:", 0) == 0;
}

// Strips OFFICE property lines - including any of their folded continuation
// lines (RFC 2425 section 5.8.1 / RFC 6350 section 3.2: a line starting
// with a space or tab continues the previous property) - from a raw vCard
// buffer before it's handed to the belcard parser, which would otherwise
// fail to parse the whole vCard because of that one unsupported property.
// Every other byte of the input, including its original line terminators
// (or lack thereof), is preserved exactly - this only ever removes bytes,
// never adds any. Deliberately not `static`: declared directly in
// vcard_tester.cpp so tests can exercise it without going through the
// belcard parser, which fails on any buffer with no trailing newline at
// all regardless of OFFICE, unrelated to this filter.
string dropUnsupportedOfficeProperty(const string &input) {
	string output;
	size_t pos = 0;
	bool skipContinuation = false;

	while (pos < input.size()) {
		size_t end = input.find('\n', pos);
		bool hasLf = end != string::npos;
		size_t len = hasLf ? end - pos + 1 : input.size() - pos;

		string line = input.substr(pos, len);
		string trimmed = line;

		if (!trimmed.empty() && trimmed.back() == '\n') trimmed.pop_back();
		if (!trimmed.empty() && trimmed.back() == '\r') trimmed.pop_back();

		if (isOfficePropertyLine(trimmed)) {
			skipContinuation = true;
		} else if (skipContinuation && !trimmed.empty() && (trimmed[0] == ' ' || trimmed[0] == '\t')) {
			// Folded continuation line of a dropped OFFICE property - drop it too.
		} else {
			skipContinuation = false;
			output += line;
		}

		if (!hasLf) break;
		pos = end + 1;
	}

	return output;
}

// Some CardDAV servers (observed with mailbox.org/Open-Xchange) send vCard 3.0 ADR values
// containing raw, unescaped commas inside a component (e.g. "Schweglerstr. 15, Tür 21" as the
// street), even though RFC 2426's text-value only allows a literal "," when escaped as "\,". Such a
// line fails to parse entirely, taking the whole contact down with it. normalizeAdrLine() escapes
// any not-already-escaped comma found in an ADR property's value before the buffer reaches the
// parser, without altering already-escaped commas (no double-escaping) or any other property.
static string normalizeAdrLine(const string &line) {
	const size_t colon = line.find(':');
	if (colon == string::npos) return line;

	// The property name ends at the first ';' (start of a parameter list) or, if there is none,
	// at the ':' itself. A '.' only marks a group prefix ("item1.ADR:...") if it appears before
	// that point - a '.' inside the value (e.g. "Musterstr." as part of a German street name,
	// which is the common case) must not be mistaken for one.
	const size_t semicolon = line.find(';');
	const size_t propertyEnd = (semicolon != string::npos && semicolon < colon) ? semicolon : colon;
	const size_t dot = line.find('.');
	const size_t propertyStart = (dot != string::npos && dot < propertyEnd) ? dot + 1 : 0;

	if (propertyEnd - propertyStart != 3 || line.compare(propertyStart, 3, "ADR") != 0) {
		return line;
	}

	string result = line.substr(0, colon + 1);
	bool escaped = false;
	for (size_t i = colon + 1; i < line.size(); ++i) {
		const char c = line[i];
		if (c == ',' && !escaped) {
			result += "\\,";
		} else {
			result += c;
		}
		escaped = (c == '\\' && !escaped);
	}
	return result;
}

static string normalizeVcard(const string &input) {
	string output;
	size_t pos = 0;
	while (pos < input.size()) {
		size_t end = input.find('\n', pos);
		bool hasLf = end != string::npos;
		size_t len = hasLf ? end - pos + 1 : input.size() - pos;
		output += normalizeAdrLine(input.substr(pos, len));
		if (!hasLf) break;
		pos = end + 1;
	}
	if (!output.empty() && output.back() != '\n') output += '\n';
	return output;
}

shared_ptr<Vcard> VcardContext::getVcardFromBuffer(const string &buffer) const {
	if (buffer.empty()) return nullptr;
	// Both preprocessing steps operate on disjoint property names (ADR vs. OFFICE) and are each
	// line-local, so applying them in either order is equivalent; dropUnsupportedOfficeProperty()
	// runs first here only because it can shrink the buffer (removes whole lines) before
	// normalizeVcard() scans what's left.
	const string processedBuffer = normalizeVcard(dropUnsupportedOfficeProperty(buffer));
	shared_ptr<belcard::BelCard> belCard = mParser->parseOne(processedBuffer);
	if (belCard) {
		return Vcard::create(belCard);
	} else {
		lError() << "[vCard] Couldn't parse buffer " << processedBuffer;
		return nullptr;
	}
}

list<shared_ptr<Vcard>> VcardContext::getVcardListFromBuffer(const string &buffer) const {
	list<shared_ptr<Vcard>> result;
	if (!buffer.empty()) {
		shared_ptr<belcard::BelCardList> belCards = mParser->parse(buffer);
		if (belCards) {
			for (const auto &belCard : belCards->getCards())
				result.push_back(Vcard::create(belCard));
		}
	}
	return result;
}

list<shared_ptr<Vcard>> VcardContext::getVcardListFromFile(const string &filename) const {
	list<shared_ptr<Vcard>> result;
	if (!filename.empty()) {
		shared_ptr<belcard::BelCardList> belCards = mParser->parseFile(filename);
		if (belCards) {
			for (const auto &belCard : belCards->getCards())
				result.push_back(Vcard::create(belCard));
		}
	}
	return result;
}

#else

VcardContext::VcardContext(bool) {
}

VcardContext *VcardContext::clone() const {
	return nullptr;
}

// -----------------------------------------------------------------------------

shared_ptr<Vcard> VcardContext::getVcardFromBuffer(BCTBX_UNUSED(const string &buffer)) const {
	return nullptr;
}

list<shared_ptr<Vcard>> VcardContext::getVcardListFromBuffer(BCTBX_UNUSED(const string &buffer)) const {
	return list<shared_ptr<Vcard>>();
}

list<shared_ptr<Vcard>> VcardContext::getVcardListFromFile(BCTBX_UNUSED(const string &filename)) const {
	return list<shared_ptr<Vcard>>();
}

#endif /* VCARD_ENABLED */

LINPHONE_END_NAMESPACE
