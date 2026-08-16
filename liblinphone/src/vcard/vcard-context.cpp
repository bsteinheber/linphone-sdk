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

static bool shouldDropVcardLine(const string &line) {
	return line.rfind("X-ALT-NOTE", 0) == 0 || line.rfind("OFFICE:", 0) == 0 ||
	       line.rfind("X-FRITZOS-PRIORITY:", 0) == 0 || line.rfind("X-FRITZOS-RINGTONE:", 0) == 0;
}



static string getVcardField(const string &input, const string &name) {
	const string key = name + ":";
	size_t pos = 0;

	while ((pos = input.find(key, pos)) != string::npos) {
		if (pos == 0 || input[pos - 1] == '\n') {
			const size_t start = pos + key.size();
			const size_t end = input.find_first_of("\r\n", start);
			return input.substr(start, end == string::npos ? string::npos : end - start);
		}
		++pos;
	}

	return "";
}

static string makeFullNameFromN(const string &n) {
	if (n.empty()) return "";

	const size_t separator = n.find(';');
	if (separator == string::npos) return n;

	const string family = n.substr(0, separator);

	const size_t next = n.find(';', separator + 1);
	const string given =
	    n.substr(separator + 1, next == string::npos ? string::npos : next - separator - 1);

	if (!given.empty() && !family.empty()) return given + " " + family;
	if (!given.empty()) return given;

	return family;
}

static string repairEmptyFullName(const string &input) {
	size_t pos = 0;

	while ((pos = input.find("FN:", pos)) != string::npos) {
		if (pos != 0 && input[pos - 1] != '\n') {
			pos += 3;
			continue;
		}

		const size_t valueStart = pos + 3;
		const size_t valueEnd = input.find_first_of("\r\n", valueStart);

		if (valueEnd != valueStart) {
			return input;
		}

		string replacement = makeFullNameFromN(getVcardField(input, "N"));

		if (replacement.empty()) {
			replacement = getVcardField(input, "ORG");
			for (char &c : replacement) {
				if (c == ';') c = ' ';
			}
		}

		if (replacement.empty()) replacement = getVcardField(input, "SORT-STRING");
		if (replacement.empty()) replacement = getVcardField(input, "TITLE");

		if (replacement.empty()) return input;

		string result = input;
		result.insert(valueStart, replacement);
		return result;
	}

	return input;
}



static string normalizeAdrLine(const string &line) {
	const size_t colon = line.find(':');
	if (colon == string::npos) return line;

	const size_t semicolon = line.find(';');
	const size_t propertyEnd =
		(semicolon != string::npos && semicolon < colon) ? semicolon : colon;

	const size_t dot = line.find('.');
	const size_t propertyStart =
		(dot != string::npos && dot < propertyEnd) ? dot + 1 : 0;

	if (propertyEnd - propertyStart != 3 ||
		line.compare(propertyStart, 3, "ADR") != 0) {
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

		if (c == '\\' && !escaped) {
			escaped = true;
		} else {
			escaped = false;
		}
	}

	return result;
}

static string normalizeVcard(const string &input) {
	string output;
	size_t pos = 0;
	bool skipContinuation = false;

	while (pos < input.size()) {
		size_t end = input.find('\n', pos);
		bool hasLf = end != string::npos;
		size_t len = hasLf ? end - pos + 1 : input.size() - pos;

		string line = input.substr(pos, len);
		string check = line;

		if (!check.empty() && check.back() == '\n') check.pop_back();
		if (!check.empty() && check.back() == '\r') check.pop_back();

		if (shouldDropVcardLine(check)) {
			skipContinuation = true;
		} else if (skipContinuation && !check.empty() && (check[0] == ' ' || check[0] == '\t')) {
			// Skip folded continuation of a removed property.
		} else {
			skipContinuation = false;
			output += normalizeAdrLine(line);
		}

		if (!hasLf) break;
		pos = end + 1;
	}

	if (!output.empty() && output.back() != '\n') {
		output += '\n';
	}

	return output;
}

shared_ptr<Vcard> VcardContext::getVcardFromBuffer(const string &buffer) const {
	if (buffer.empty()) return nullptr;

	const string normalizedBuffer = repairEmptyFullName(normalizeVcard(buffer));
	shared_ptr<belcard::BelCard> belCard = mParser->parseOne(normalizedBuffer);

	if (belCard) {
		return Vcard::create(belCard);
	} else {
		lError() << "[vCard] Couldn't parse buffer " << normalizedBuffer;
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
