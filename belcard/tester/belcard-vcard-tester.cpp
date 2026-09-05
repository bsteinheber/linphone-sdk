/*
    belcard-vcard-tester.cpp
    Copyright (C) 2015  Belledonne Communications SARL

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "belcard-tester.hpp"
#include "belcard/belcard.hpp"
#include "belcard/belcard_parser.hpp"
#include "belcard/belcard_utils.hpp"
#include <belr/belr.h>

#include <bctoolbox/logging.h>
#include <bctoolbox/tester.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace ::std;
using namespace ::belr;
using namespace ::belcard;

static string openFile(const char *name) {
	char *res = bc_tester_res(name);

	ifstream istr(res, std::ios::binary);
	if (!istr.is_open()) {
		BC_FAIL("File couldn't be opened!");
	}

	bctbx_free(res);

	stringstream vcardStream;
	vcardStream << istr.rdbuf();
	string vcard = vcardStream.str();
	return vcard;
}

static void folding(void) {
	string vcard = openFile("vcards/foldtest.vcf");
	string folded_vcard = belcard_fold(vcard);
	string unfolded_vcard = openFile("vcards/unfoldtest.vcf");
	BC_ASSERT_EQUAL(unfolded_vcard.compare(folded_vcard), 0, int, "%d");
}

static void unfolding(void) {
	string vcard = openFile("vcards/unfoldtest.vcf");
	string unfolded_vcard = belcard_unfold(vcard);
	string folded_vcard = openFile("vcards/foldtest.vcf");
	BC_ASSERT_EQUAL(folded_vcard.compare(unfolded_vcard), 0, int, "%d");
}

static void vcard_parsing(void) {
	string vcard = openFile("vcards/vcard.vcf");

	BelCardParser *parser = new BelCardParser();
	BC_ASSERT_FALSE(parser->isUsingV3Grammar());
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard != NULL)) {
		delete (parser);
		return;
	}
	BC_ASSERT_TRUE(belCard->assertRFCCompliance());

	string vcard2 = belCard->toFoldedString();
	BC_ASSERT_EQUAL(vcard2.compare(vcard), 0, int, "%d");
	delete (parser);
}

static void vcards_parsing(void) {
	string vcards = openFile("vcards/vcards.vcf");

	BelCardParser *parser = new BelCardParser();
	BC_ASSERT_FALSE(parser->isUsingV3Grammar());
	shared_ptr<BelCardList> belCards = parser->parse(vcards);
	if (!BC_ASSERT_TRUE(belCards != NULL)) {
		delete (parser);
		return;
	}
	BC_ASSERT_EQUAL((unsigned int)belCards->getCards().size(), 2, unsigned int, "%u");

	string vcards2 = belCards->toString();
	BC_ASSERT_EQUAL(vcards2.compare(vcards), 0, int, "%d");
	delete (parser);
}

static void create_vcard_from_api(void) {
	shared_ptr<BelCard> belCard = BelCard::create<BelCard>();
	if (!BC_ASSERT_TRUE(belCard != NULL)) return;
	BC_ASSERT_FALSE(belCard->assertRFCCompliance());

	shared_ptr<BelCardFullName> fn = BelCard::create<BelCardFullName>();
	fn->setValue("Sylvain Berfini");
	belCard->setFullName(fn);
	BC_ASSERT_TRUE(belCard->assertRFCCompliance());
	BC_ASSERT(belCard->getFullName()->toString() == fn->toString());

	fn = BelCard::create<BelCardFullName>();
	fn->setValue("Belcard Tester");
	belCard->setFullName(fn);
	BC_ASSERT(belCard->getFullName()->toString() == fn->toString());

	string vcard = belCard->toString();
	BelCardParser *parser = new BelCardParser();
	BC_ASSERT_FALSE(parser->isUsingV3Grammar());
	shared_ptr<BelCard> belCard2 = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard2 != NULL)) {
		delete (parser);
		return;
	}
	BC_ASSERT_TRUE(belCard2->assertRFCCompliance());
	string vcard2 = belCard2->toString();
	BC_ASSERT_EQUAL(vcard.compare(vcard2), 0, unsigned, "%d");
	delete (parser);
}

static void property_sort_using_pref_param(void) {
	shared_ptr<BelCard> belCard = BelCard::create<BelCard>();
	BC_ASSERT_TRUE(belCard != NULL);

	shared_ptr<BelCardImpp> impp1 = BelCardImpp::parse("IMPP;TYPE=home;PREF=2:sip:viish@sip.linphone.org\r\n", true);
	BC_ASSERT_TRUE(impp1 != NULL);

	shared_ptr<BelCardImpp> impp2 = BelCardImpp::parse("IMPP;PREF=1;TYPE=work:sip:sylvain@sip.linphone.org\r\n", true);
	BC_ASSERT_TRUE(impp2 != NULL);

	belCard->addImpp(impp1);
	belCard->addImpp(impp2);

	const list<shared_ptr<BelCardImpp>> imppList = belCard->getImpp();
	BC_ASSERT_EQUAL((unsigned int)imppList.size(), 2, unsigned int, "%u");
	BC_ASSERT_TRUE(imppList.front() == impp2);
	BC_ASSERT_TRUE(imppList.back() == impp1);

	const list<shared_ptr<BelCardProperty>> propertiesList = belCard->getProperties();
	BC_ASSERT_EQUAL((unsigned int)propertiesList.size(), 2, unsigned int, "%u");

	belCard->removeImpp(impp1);
	BC_ASSERT_EQUAL((unsigned int)belCard->getImpp().size(), 1, unsigned int, "%u");
	BC_ASSERT_EQUAL((unsigned int)belCard->getProperties().size(), 1, unsigned int, "%u");
}

static void vcard3_parsing(void) {
	string vcard = openFile("vcards3/franck.vcard");

	BelCardParser *parser = new BelCardParser(true);
	BC_ASSERT_TRUE(parser->isUsingV3Grammar());
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard != NULL)) {
		delete (parser);
		return;
	}
	BC_ASSERT_TRUE(belCard->assertRFCCompliance());

	string vcard2 = belCard->toFoldedString();
	BC_ASSERT_EQUAL(vcard2.compare(vcard), 0, int, "%d");
	delete (parser);
}

static void vcards3_parsing(void) {
	string vcards = openFile("vcards3/list.vcard");

	BelCardParser *parser = new BelCardParser(true);
	BC_ASSERT_TRUE(parser->isUsingV3Grammar());
	shared_ptr<BelCardList> belCards = parser->parse(vcards);
	if (!BC_ASSERT_TRUE(belCards != NULL)) {
		delete (parser);
		return;
	}
	BC_ASSERT_EQUAL((unsigned int)belCards->getCards().size(), 2, unsigned int, "%u");

	string vcards2 = belCards->toString();
	BC_ASSERT_EQUAL(vcards2.compare(vcards), 0, int, "%d");
	delete (parser);
}

static void create_vcard3_from_api(void) {
	shared_ptr<BelCard> belCard = BelCard::createV3<BelCard>();
	if (!BC_ASSERT_TRUE(belCard != NULL)) return;
	BC_ASSERT_FALSE(belCard->assertRFCCompliance());

	shared_ptr<BelCardFullName> fn = BelCard::createV3<BelCardFullName>();
	fn->setValue("Sylvain Berfini");
	belCard->setFullName(fn);
	BC_ASSERT_FALSE(belCard->assertRFCCompliance()); // For vCard 3 N property is also mandatory according to RFC 2426

	shared_ptr<BelCardName> n = BelCard::createV3<BelCardName>();
	n->setValue("Sylvain Berfini");
	belCard->setName(n);
	BC_ASSERT_TRUE(belCard->assertRFCCompliance());
	BC_ASSERT(belCard->getFullName()->toString() == fn->toString());

	fn = BelCard::createV3<BelCardFullName>();
	fn->setValue("Belcard Tester");
	belCard->setFullName(fn);
	BC_ASSERT(belCard->getFullName()->toString() == fn->toString());
	string vcard = belCard->toString();

	BelCardParser *parser = new BelCardParser(true);
	BC_ASSERT_TRUE(parser->isUsingV3Grammar());
	shared_ptr<BelCard> belCard2 = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard2 != NULL)) {
		delete (parser);
		return;
	}

	BC_ASSERT_TRUE(belCard2->assertRFCCompliance());
	string vcard2 = belCard2->toString();
	BC_ASSERT_EQUAL(vcard.compare(vcard2), 0, unsigned, "%d");
	delete (parser);
}

static void vcard3_parsing_of_vcard4_file(void) {
	string vcard = openFile("vcards/vcard.vcf");

	BelCardParser *parser = new BelCardParser(true);
	BC_ASSERT_TRUE(parser->isUsingV3Grammar());
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	BC_ASSERT_PTR_NULL(belCard);
	delete (parser);
}

static void vcard4_parsing_of_vcard3_file(void) {
	string vcard = openFile("vcards3/franck.vcard");

	BelCardParser *parser = new BelCardParser();
	BC_ASSERT_FALSE(parser->isUsingV3Grammar());
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	BC_ASSERT_PTR_NULL(belCard);
	delete (parser);
}

static string buildAdrTestVcard(const string &adrLine) {
	return "BEGIN:VCARD\r\n"
	       "VERSION:3.0\r\n"
	       "N:Test;User;;;\r\n"
	       "FN:Test User\r\n" +
	       adrLine + "\r\n" + "END:VCARD\r\n";
}

// vCard 3.0 ADR-value component count: RFC 2426 §4 defines
// "adr-value = 0*6(text-value \";\") text-value", i.e. 1 to 7 components, with trailing components
// allowed to be omitted entirely rather than left as empty fields. belcard's vcard3_rules previously
// required a minimum of 7 components ("6*(text-value \";\") text-value"), rejecting any vCard 3.0 ADR
// with fewer - which is the majority of real-world CardDAV addresses (mailbox.org/Open-Xchange
// sample: 147 of 196 ADR lines had fewer than 7 components).
//
// These build a full vCard and use a fresh BelCardParser(true), like vcard3_parsing() above, rather
// than BelCardAddress::parse()/test_property(): BelCardParser::getInstance() is a process-wide
// singleton that locks to whichever v3-ness its first caller anywhere in the test binary requested,
// so a property-level test_property(..., true) call can silently run against the 4.0 grammar
// depending on suite order. Constructing the parser directly avoids that.

static void adr_v3_component_count_single(void) {
	// The minimal valid ADR-value: no separators at all.
	string vcard = buildAdrTestVcard("ADR;TYPE=home:Streetonly");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getAddresses().size(), 1, unsigned int, "%u");
		BC_ASSERT_EQUAL(belCard->getAddresses().front()->getValue().compare("Streetonly"), 0, int, "%d");
	}
	delete (parser);
}

// Regression test for the vCard 3.0 text-value ESCAPED-CHAR/SAFE-CHAR ordering fix. SAFE-CHAR's
// character class includes the backslash, so under a first-match-wins (PEG) grammar engine like
// belr, trying SAFE-CHAR before ESCAPED-CHAR meant a lone '\' was always consumed as an ordinary
// SAFE-CHAR and the two-character escape sequence that should have followed it ("\,", "\;", ...)
// was never reached: an escaped comma or semicolon in ANY vCard 3.0 text-value (not just ADR)
// failed to parse. This uses NOTE, which - unlike ADR - serializes through the generic,
// always-escaping BelCardProperty::serialize(), so a full byte-exact round trip is expected.
static void v3_text_value_escaped_comma_and_semicolon(void) {
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Test;User;;;\r\nFN:Test User\r\n"
	               "NOTE:Line one\\, with a comma and a\\; semicolon\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getNotes().size(), 1, unsigned int, "%u");
		if (!belCard->getNotes().empty()) {
			BC_ASSERT_EQUAL(
			    belCard->getNotes().front()->getValue().compare("Line one, with a comma and a; semicolon"), 0, int,
			    "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void adr_v3_component_count_below_seven(void) {
	// Real, anonymized mailbox.org/Open-Xchange CardDAV address: only 4 of the 7 components are
	// present (PO box, extended address, region and country are omitted, not left empty).
	string vcard = buildAdrTestVcard("ADR;TYPE=WORK,PREF:;;Musterstr. 1;Musterstadt");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getAddresses().size(), 1, unsigned int, "%u");
		BC_ASSERT_EQUAL(belCard->getAddresses().front()->getValue().compare(";;Musterstr. 1;Musterstadt"), 0, int,
		                 "%d");
	}
	delete (parser);
}

static void adr_v3_component_count_seven(void) {
	// A fully-populated 7-component address must keep parsing (no regression from relaxing the
	// previous, incorrect minimum of 7).
	string vcard = buildAdrTestVcard("ADR;TYPE=home:;;Beispielweg 1;Beispielstadt;;12345;Germany");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	BC_ASSERT_TRUE(belCard != NULL);
	delete (parser);
}

static void adr_v3_component_count_eight_rejected(void) {
	// RFC 2426 caps ADR-value at 7 components. An 8th component must not be silently accepted (e.g.
	// truncated/dropped) - the whole vCard must fail to parse.
	string vcard = buildAdrTestVcard("ADR;TYPE=home:;;;;;;;extra");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	BC_ASSERT_PTR_NULL(belCard);
	delete (parser);
}

static void adr_v3_component_count_roundtrip_reparse(void) {
	// Parse -> serialize -> reparse must preserve a <7-component, comma-free address unchanged.
	string vcard = buildAdrTestVcard("ADR;TYPE=home:;;Musterstr. 1;Musterstadt");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard != NULL)) {
		delete (parser);
		return;
	}
	string serialized = belCard->toFoldedString();
	BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	delete (parser);

	BelCardParser *parser2 = new BelCardParser(true);
	shared_ptr<BelCard> belCard2 = parser2->parseOne(serialized);
	if (BC_ASSERT_TRUE(belCard2 != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard2->getAddresses().size(), 1, unsigned int, "%u");
		BC_ASSERT_EQUAL(belCard2->getAddresses().front()->getValue().compare(";;Musterstr. 1;Musterstadt"), 0, int,
		                 "%d");
		BC_ASSERT_EQUAL(belCard2->toFoldedString().compare(serialized), 0, int, "%d");
	}
	delete (parser2);
}

static void adr_v3_parse_serialize_reparse_idempotent(void) {
	// End-to-end regression for the BelCardAddress::serialize() v3 fix: unlike
	// belcard-addressing-tester.cpp's direct-construction unit tests, this goes through the actual
	// parser, so it needs a comma-free, exactly-7-component ADR to stay independent of the two
	// other, separately-fixed/tracked prerequisites for a *comma* to survive this cycle (the
	// vCard3 text-value grammar fix in fix/vcard3-escaped-comma-in-adr, and the ADR-value
	// component-count grammar fix in fix/belcard-vcard3-adr-component-count) - neither of which is
	// part of this branch. Real, anonymized mailbox.org/Open-Xchange address.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Test;User;;;\r\nFN:Test User\r\n"
	               "ADR;TYPE=HOME,PREF:;;Monikastr. 8;München;;81827;Deutschland\r\n"
	               "END:VCARD\r\n";

	string current = vcard;
	for (int round = 0; round < 3; round++) {
		BelCardParser *parser = new BelCardParser(true);
		shared_ptr<BelCard> belCard = parser->parseOne(current);
		if (!BC_ASSERT_TRUE(belCard != NULL)) {
			delete (parser);
			return;
		}
		BC_ASSERT_EQUAL((unsigned int)belCard->getAddresses().size(), 1, unsigned int, "%u");
		if (!belCard->getAddresses().empty()) {
			BC_ASSERT_EQUAL(belCard->getAddresses().front()->getValue().compare(
			                    ";;Monikastr. 8;München;;81827;Deutschland"),
			                0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		// Idempotent: every round must reproduce the exact same bytes, including the very first
		// (the original input already has raw ';' separators and no characters needing escaping).
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
		current = serialized;
		delete (parser);
	}
}

static void rev_v3_extended_iso8601(void) {
	// Regression test for the vCard 3.0 REV-VALUE extended-ISO-8601 fix. RFC 2425/2426's
	// date-time type only allows the ISO 8601 *basic* format (no separators, e.g.
	// "20261022T120000Z"), but real-world CardDAV servers (observed with mailbox.org/
	// Open-Xchange) emit REV values in the ISO 8601 *extended* format (with "-"/":") even
	// inside a VERSION:3.0 document. Since REV is one alternative among the properties making
	// up "1*property", a REV value that fails to match takes the whole vCard down with it -
	// this uses a real value taken from mailbox.org/Open-Xchange contact data, which affects
	// 459/459 contacts in a real address book sample.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Bullmann;Christine;;;\r\nFN:Christine Bullmann\r\n"
	               "REV:2026-03-01T15:26:07Z\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		if (BC_ASSERT_TRUE(belCard->getRevision() != NULL)) {
			BC_ASSERT_EQUAL(belCard->getRevision()->getValue().compare("2026-03-01T15:26:07Z"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void rev_v3_extended_iso8601_roundtrip_reparse(void) {
	// Parse -> serialize -> reparse must preserve the extended-ISO-8601 REV value unchanged.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Bullmann;Christine;;;\r\nFN:Christine Bullmann\r\n"
	               "REV:2026-03-01T15:26:07Z\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard != NULL)) {
		delete (parser);
		return;
	}
	string serialized = belCard->toFoldedString();
	BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	delete (parser);

	BelCardParser *parser2 = new BelCardParser(true);
	shared_ptr<BelCard> belCard2 = parser2->parseOne(serialized);
	if (BC_ASSERT_TRUE(belCard2 != NULL) && BC_ASSERT_TRUE(belCard2->getRevision() != NULL)) {
		BC_ASSERT_EQUAL(belCard2->getRevision()->getValue().compare("2026-03-01T15:26:07Z"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard2->toFoldedString().compare(serialized), 0, int, "%d");
	}
	delete (parser2);
}

static void rev_v3_basic_iso8601_still_works(void) {
	// Control case: the pre-existing ISO 8601 *basic* format (no separators) that REV-VALUE
	// already supported must keep working unchanged - the new extended-format alternative is
	// additive and requires literal "-"/":" separators it cannot find in this input, so it
	// must fall through to the untouched date-time/date alternatives.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Bullmann;Christine;;;\r\nFN:Christine Bullmann\r\n"
	               "REV:20261022T120000Z\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		if (BC_ASSERT_TRUE(belCard->getRevision() != NULL)) {
			BC_ASSERT_EQUAL(belCard->getRevision()->getValue().compare("20261022T120000Z"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void bday_v3_extended_iso8601(void) {
	// Regression test for the vCard 3.0 BDAY-VALUE extended-ISO-8601 fix. RFC 2425/2426's
	// date type only allows the ISO 8601 *basic* format (no separators, e.g. "20001011"), but
	// real-world CardDAV servers (observed with mailbox.org/Open-Xchange) emit BDAY values in
	// the ISO 8601 *extended* format (with "-") even inside a VERSION:3.0 document. Since BDAY
	// is one alternative among the properties making up "1*property", a BDAY value that fails
	// to match takes the whole vCard down with it - this uses a real value taken from
	// mailbox.org/Open-Xchange contact data, which affects 92/459 contacts in a real address
	// book sample.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Steinheber;Stefan;;;\r\nFN:Stefan Steinheber\r\n"
	               "BDAY:2000-10-11\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		if (BC_ASSERT_TRUE(belCard->getBirthday() != NULL)) {
			BC_ASSERT_EQUAL(belCard->getBirthday()->getValue().compare("2000-10-11"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void bday_v3_extended_iso8601_roundtrip_reparse(void) {
	// Parse -> serialize -> reparse must preserve the extended-ISO-8601 BDAY value unchanged.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Steinheber;Stefan;;;\r\nFN:Stefan Steinheber\r\n"
	               "BDAY:2000-10-11\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard != NULL)) {
		delete (parser);
		return;
	}
	string serialized = belCard->toFoldedString();
	BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	delete (parser);

	BelCardParser *parser2 = new BelCardParser(true);
	shared_ptr<BelCard> belCard2 = parser2->parseOne(serialized);
	if (BC_ASSERT_TRUE(belCard2 != NULL) && BC_ASSERT_TRUE(belCard2->getBirthday() != NULL)) {
		BC_ASSERT_EQUAL(belCard2->getBirthday()->getValue().compare("2000-10-11"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard2->toFoldedString().compare(serialized), 0, int, "%d");
	}
	delete (parser2);
}

static void bday_v3_basic_iso8601_still_works(void) {
	// Control case: the pre-existing ISO 8601 *basic* format (no separators) that BDAY-VALUE
	// already supported must keep working unchanged - the new extended-format alternative is
	// additive and requires a literal "-" separator it cannot find in this input, so it must
	// fall through to the untouched date/date-time alternatives.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Steinheber;Stefan;;;\r\nFN:Stefan Steinheber\r\n"
	               "BDAY:20001011\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		if (BC_ASSERT_TRUE(belCard->getBirthday() != NULL)) {
			BC_ASSERT_EQUAL(belCard->getBirthday()->getValue().compare("20001011"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void url_v3_without_scheme(void) {
	// Regression test for the vCard 3.0 URL-VALUE scheme-fallback fix. URL-VALUE = URI
	// requires a literal "scheme:" prefix, so a bare domain name (no "http://"/"https://")
	// can never match it. Real-world CardDAV servers (observed with mailbox.org/Open-Xchange)
	// commonly emit such schemaless URL values. Since URL is one alternative among the
	// properties making up "1*property", a URL value that fails to match takes the whole
	// vCard down with it - this uses a real value taken from mailbox.org/Open-Xchange contact
	// data, which affects 5/459 contacts (of 6 total with a URL property) in a real address
	// book sample.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Test;User;;;\r\nFN:Test User\r\n"
	               "URL:www.klinik-ebe.de\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getURLs().size(), 1, unsigned int, "%u");
		if (!belCard->getURLs().empty()) {
			BC_ASSERT_EQUAL(belCard->getURLs().front()->getValue().compare("www.klinik-ebe.de"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void url_v3_without_scheme_roundtrip_reparse(void) {
	// Parse -> serialize -> reparse must preserve the schemaless URL value unchanged.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Test;User;;;\r\nFN:Test User\r\n"
	               "URL:www.klinik-ebe.de\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard != NULL)) {
		delete (parser);
		return;
	}
	string serialized = belCard->toFoldedString();
	BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	delete (parser);

	BelCardParser *parser2 = new BelCardParser(true);
	shared_ptr<BelCard> belCard2 = parser2->parseOne(serialized);
	if (BC_ASSERT_TRUE(belCard2 != NULL) && BC_ASSERT_TRUE(!belCard2->getURLs().empty())) {
		BC_ASSERT_EQUAL(belCard2->getURLs().front()->getValue().compare("www.klinik-ebe.de"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard2->toFoldedString().compare(serialized), 0, int, "%d");
	}
	delete (parser2);
}

static void url_v3_http_scheme_still_works(void) {
	// Control case: a fully-qualified http:// URL must keep matching the pre-existing URI
	// alternative unchanged - the new text-value fallback is only tried second and cannot
	// shadow it.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Test;User;;;\r\nFN:Test User\r\n"
	               "URL:http://www.example.com\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getURLs().size(), 1, unsigned int, "%u");
		if (!belCard->getURLs().empty()) {
			BC_ASSERT_EQUAL(belCard->getURLs().front()->getValue().compare("http://www.example.com"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void url_v3_https_scheme_still_works(void) {
	// Control case: a fully-qualified https:// URL must keep matching the pre-existing URI
	// alternative unchanged.
	string vcard = "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Test;User;;;\r\nFN:Test User\r\n"
	               "URL:https://www.example.com\r\n"
	               "END:VCARD\r\n";

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getURLs().size(), 1, unsigned int, "%u");
		if (!belCard->getURLs().empty()) {
			BC_ASSERT_EQUAL(belCard->getURLs().front()->getValue().compare("https://www.example.com"), 0, int,
			                 "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static string buildNTestVcard(const string &nLine) {
	return "BEGIN:VCARD\r\n"
	       "VERSION:3.0\r\n" +
	       nLine + "\r\n" + "FN:Test User\r\n" + "END:VCARD\r\n";
}

// vCard 3.0 N-value component count: RFC 2426 §3.1.1 defines "N" as having up to five
// components (family name, given name, additional names, honorific prefixes, honorific
// suffixes), separated by ";", with trailing components allowed to be omitted entirely
// rather than left as empty fields - the same rationale already fixed for ADR-value in
// fix/belcard-vcard3-adr-component-count. belcard's vcard3_rules previously required all
// five components to be present ("N-FN \";\" N-GN \";\" N-AN \";\" N-prefixes \";\"
// N-suffixes"), rejecting any vCard 3.0 N value with fewer - real-world CardDAV servers
// (observed with mailbox.org/Open-Xchange) commonly emit such shortened N values once a
// contact has been edited server-side, e.g. "N:Clemens;Voll" instead of
// "N:Clemens;Voll;;;". This affected 12/459 real contacts in a sample where the contact had
// been recently edited on the server (0/459 at the time the address book was first
// exported, since belcard's own serializer always writes the full five-component form -
// the gap only surfaces once a differently-behaving server writes the vCard).
//
// These build a full vCard and use a fresh BelCardParser(true), like vcard3_parsing() above,
// rather than BelCardName::parse()/test_property(): BelCardParser::getInstance() is a
// process-wide singleton that locks to whichever v3-ness its first caller anywhere in the
// test binary requested, so a property-level test_property(..., true) call can silently run
// against the 4.0 grammar depending on suite order. Constructing the parser directly avoids
// that.

static void n_v3_component_count_two(void) {
	// The real-world case: only family and given name, no trailing separators at all.
	string vcard = buildNTestVcard("N:Clemens;Voll");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL) && BC_ASSERT_TRUE(belCard->getName() != NULL)) {
		BC_ASSERT_EQUAL(belCard->getName()->getFamilyName().compare("Clemens"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getGivenName().compare("Voll"), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getAdditionalName().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getPrefixes().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getSuffixes().size(), 0, int, "%d");
	}
	delete (parser);
}

static void n_v3_component_count_two_trailing_one_semi(void) {
	string vcard = buildNTestVcard("N:Clemens;Voll;");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL) && BC_ASSERT_TRUE(belCard->getName() != NULL)) {
		BC_ASSERT_EQUAL(belCard->getName()->getFamilyName().compare("Clemens"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getGivenName().compare("Voll"), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getAdditionalName().size(), 0, int, "%d");
	}
	delete (parser);
}

static void n_v3_component_count_two_trailing_two_semi(void) {
	string vcard = buildNTestVcard("N:Clemens;Voll;;");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL) && BC_ASSERT_TRUE(belCard->getName() != NULL)) {
		BC_ASSERT_EQUAL(belCard->getName()->getFamilyName().compare("Clemens"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getGivenName().compare("Voll"), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getAdditionalName().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getPrefixes().size(), 0, int, "%d");
	}
	delete (parser);
}

static void n_v3_component_count_full_five(void) {
	// Control case: the full, already-supported five-component form (with three empty
	// trailing components) must keep parsing unchanged - no regression from relaxing the
	// previous, incorrect requirement of exactly five components.
	string vcard = buildNTestVcard("N:Clemens;Voll;;;");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL) && BC_ASSERT_TRUE(belCard->getName() != NULL)) {
		BC_ASSERT_EQUAL(belCard->getName()->getFamilyName().compare("Clemens"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getGivenName().compare("Voll"), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getAdditionalName().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getPrefixes().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getSuffixes().size(), 0, int, "%d");
	}
	delete (parser);
}

static void n_v3_component_count_all_five_filled(void) {
	// A fully-populated five-component name must keep parsing correctly.
	string vcard = buildNTestVcard("N:Steinheber;Bernhard;Michael;Dr.;Jr.");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL) && BC_ASSERT_TRUE(belCard->getName() != NULL)) {
		BC_ASSERT_EQUAL(belCard->getName()->getFamilyName().compare("Steinheber"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getGivenName().compare("Bernhard"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getAdditionalName().compare("Michael"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getPrefixes().compare("Dr."), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getSuffixes().compare("Jr."), 0, int, "%d");
	}
	delete (parser);
}

static void n_v3_component_count_family_only_short_form(void) {
	// Only the mandatory first component, no separators at all.
	string vcard = buildNTestVcard("N:Steinheber");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL) && BC_ASSERT_TRUE(belCard->getName() != NULL)) {
		BC_ASSERT_EQUAL(belCard->getName()->getFamilyName().compare("Steinheber"), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getGivenName().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getAdditionalName().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getPrefixes().size(), 0, int, "%d");
		BC_ASSERT_EQUAL((int)belCard->getName()->getSuffixes().size(), 0, int, "%d");
	}
	delete (parser);
}

static void n_v3_component_count_empty_family_nonempty_given(void) {
	// Real, anonymized mailbox.org/Open-Xchange pattern for organization-as-contact entries:
	// empty family name, non-empty given name (which holds the organization's display name).
	string vcard = buildNTestVcard("N:;ADAC Pannenhilfe");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL) && BC_ASSERT_TRUE(belCard->getName() != NULL)) {
		BC_ASSERT_EQUAL((int)belCard->getName()->getFamilyName().size(), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard->getName()->getGivenName().compare("ADAC Pannenhilfe"), 0, int, "%d");
	}
	delete (parser);
}

static void n_v3_component_count_roundtrip_reparse(void) {
	// Parse -> serialize -> reparse must preserve a shortened, two-component N value
	// unchanged (the serializer always re-emits the full five-component form, matching what
	// belcard's own client already writes on PUT - this must stay stable across repeated
	// round trips).
	string vcard = buildNTestVcard("N:Clemens;Voll");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (!BC_ASSERT_TRUE(belCard != NULL)) {
		delete (parser);
		return;
	}
	string serialized = belCard->toFoldedString();
	delete (parser);

	BelCardParser *parser2 = new BelCardParser(true);
	shared_ptr<BelCard> belCard2 = parser2->parseOne(serialized);
	if (BC_ASSERT_TRUE(belCard2 != NULL) && BC_ASSERT_TRUE(belCard2->getName() != NULL)) {
		BC_ASSERT_EQUAL(belCard2->getName()->getFamilyName().compare("Clemens"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard2->getName()->getGivenName().compare("Voll"), 0, int, "%d");
		BC_ASSERT_EQUAL(belCard2->toFoldedString().compare(serialized), 0, int, "%d");
	}
	delete (parser2);
}


static string buildEmailTestVcard(const string &emailLine) {
	return "BEGIN:VCARD\r\n"
	       "VERSION:3.0\r\n"
	       "N:Test;User;;;\r\n"
	       "FN:Test User\r\n" +
	       emailLine + "\r\n" + "END:VCARD\r\n";
}

// vCard 3.0 EMAIL parameters: RFC 2426 §3.3.2 restricts EMAIL's parameters to "TYPE" plus the
// generic extension mechanism ("iana-token" / "x-name" any-param, per §4). belcard's
// vcard3_rules previously only accepted TYPE-param ("EMAIL-PARAM = TYPE-param"), rejecting any
// vCard 3.0 EMAIL property carrying an extension parameter. Real-world CardDAV servers
// (observed with mailbox.org/Open-Xchange) commonly emit an "X-CN=" parameter (an Outlook/
// Exchange-style display-name annotation) alongside TYPE - this affected 2/459 real contacts
// in a sample. A vCard whose EMAIL property fails to match takes the whole vCard down with it,
// since EMAIL is one alternative among the properties making up "1*property".
//
// The fix is two-part, mirroring how ADR/IMPP already handle this: the grammar rule itself
// ("EMAIL-PARAM = TYPE-param / any-param") plus registering the v3 "any-param" collector in
// BelCardEmail::setHandlerAndCollectors() (belcard_communication.cpp) - the vCard 3.0 branch
// had no "any-param" collector at all (unlike the vCard 4.0 branch, and unlike ADR's own v3
// branch), so without this second half a matched "any-param" would parse successfully but be
// silently dropped on serialize rather than round-tripped, unlike TYPE-param.
//
// These build a full vCard and use a fresh BelCardParser(true), like vcard3_parsing() above,
// rather than BelCardEmail::parse()/test_property(): BelCardParser::getInstance() is a
// process-wide singleton that locks to whichever v3-ness its first caller anywhere in the test
// binary requested, so a property-level test_property(..., true) call can silently run against
// the 4.0 grammar depending on suite order. Constructing the parser directly avoids that.

static void email_v3_plain_no_param(void) {
	// Control case: EMAIL without any parameter must keep working unchanged.
	string vcard = buildEmailTestVcard("EMAIL:plain@example.com");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getEmails().size(), 1, unsigned int, "%u");
		if (!belCard->getEmails().empty()) {
			BC_ASSERT_EQUAL(belCard->getEmails().front()->getValue().compare("plain@example.com"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void email_v3_type_work_still_works(void) {
	// Control case: the pre-existing, already-supported single-TYPE form must keep working
	// unchanged - the new any-param alternative is only tried second and cannot shadow it.
	string vcard = buildEmailTestVcard("EMAIL;TYPE=work:work@example.com");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getEmails().size(), 1, unsigned int, "%u");
		if (!belCard->getEmails().empty()) {
			BC_ASSERT_EQUAL(belCard->getEmails().front()->getValue().compare("work@example.com"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void email_v3_type_pref_work_still_works(void) {
	// Control case: the pre-existing, already-supported multi-value TYPE form must keep
	// working unchanged.
	string vcard = buildEmailTestVcard("EMAIL;TYPE=PREF,work:pref@example.com");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getEmails().size(), 1, unsigned int, "%u");
		if (!belCard->getEmails().empty()) {
			BC_ASSERT_EQUAL(belCard->getEmails().front()->getValue().compare("pref@example.com"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void email_v3_x_cn_with_type_real_case(void) {
	// The real mailbox.org/Open-Xchange case: an "X-CN=" extension parameter alongside TYPE.
	string vcard =
	    buildEmailTestVcard("EMAIL;X-CN=richsteinheber@yahoo.com;TYPE=PREF,work:richsteinheber@yahoo.com");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getEmails().size(), 1, unsigned int, "%u");
		if (!belCard->getEmails().empty()) {
			BC_ASSERT_EQUAL(
			    belCard->getEmails().front()->getValue().compare("richsteinheber@yahoo.com"), 0, int, "%d");
		}
		// Round trip must preserve the X-CN parameter, not just TYPE - this is what the
		// v3 "any-param" collector registration (not just the grammar rule) is responsible for.
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void email_v3_type_before_x_param(void) {
	// Same combination, reversed parameter order (TYPE first, extension parameter second) -
	// order must not matter.
	string vcard = buildEmailTestVcard("EMAIL;TYPE=work;X-CN=Some Name:reversed@example.com");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getEmails().size(), 1, unsigned int, "%u");
		if (!belCard->getEmails().empty()) {
			BC_ASSERT_EQUAL(belCard->getEmails().front()->getValue().compare("reversed@example.com"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}

static void email_v3_two_x_params_without_type(void) {
	// Control: multiple extension parameters, no TYPE at all - any-param alone must suffice.
	string vcard = buildEmailTestVcard("EMAIL;X-CN=Some Name;X-FOO=bar:multi@example.com");

	BelCardParser *parser = new BelCardParser(true);
	shared_ptr<BelCard> belCard = parser->parseOne(vcard);
	if (BC_ASSERT_TRUE(belCard != NULL)) {
		BC_ASSERT_EQUAL((unsigned int)belCard->getEmails().size(), 1, unsigned int, "%u");
		if (!belCard->getEmails().empty()) {
			BC_ASSERT_EQUAL(belCard->getEmails().front()->getValue().compare("multi@example.com"), 0, int, "%d");
		}
		string serialized = belCard->toFoldedString();
		BC_ASSERT_EQUAL(serialized.compare(vcard), 0, int, "%d");
	}
	delete (parser);
}


static test_t tests[] = {
    TEST_NO_TAG("Folding", folding),
    TEST_NO_TAG("Unfolding", unfolding),
    TEST_NO_TAG("VCard parsing", vcard_parsing),
    TEST_NO_TAG("VCards parsing", vcards_parsing),
    TEST_NO_TAG("VCard created from scratch", create_vcard_from_api),
    TEST_NO_TAG("Property sort using pref param", property_sort_using_pref_param),
    TEST_NO_TAG("VCard 3.0 parsing", vcard3_parsing),
    TEST_NO_TAG("VCards 3.0 parsing", vcards3_parsing),
    TEST_NO_TAG("VCard 3.0 created from scratch", create_vcard3_from_api),
    TEST_NO_TAG("Parse vCard 4.0 file with 3.0 grammar", vcard3_parsing_of_vcard4_file),
    TEST_NO_TAG("Parse vCard 3.0 file with 4.0 grammar", vcard4_parsing_of_vcard3_file),
    TEST_NO_TAG("VCard 3.0 ADR with a single component", adr_v3_component_count_single),
    TEST_NO_TAG("VCard 3.0 text-value escaped comma and semicolon", v3_text_value_escaped_comma_and_semicolon),
    TEST_NO_TAG("VCard 3.0 ADR with fewer than seven components", adr_v3_component_count_below_seven),
    TEST_NO_TAG("VCard 3.0 ADR with exactly seven components", adr_v3_component_count_seven),
    TEST_NO_TAG("VCard 3.0 ADR with eight components is rejected", adr_v3_component_count_eight_rejected),
    TEST_NO_TAG("VCard 3.0 ADR roundtrip reparse", adr_v3_component_count_roundtrip_reparse),
    TEST_NO_TAG("VCard 3.0 ADR parse/serialize/reparse idempotent", adr_v3_parse_serialize_reparse_idempotent),
    TEST_NO_TAG("VCard 3.0 REV extended ISO 8601", rev_v3_extended_iso8601),
    TEST_NO_TAG("VCard 3.0 REV extended ISO 8601 roundtrip reparse", rev_v3_extended_iso8601_roundtrip_reparse),
    TEST_NO_TAG("VCard 3.0 REV basic ISO 8601 still works", rev_v3_basic_iso8601_still_works),
    TEST_NO_TAG("VCard 3.0 BDAY extended ISO 8601", bday_v3_extended_iso8601),
    TEST_NO_TAG("VCard 3.0 BDAY extended ISO 8601 roundtrip reparse", bday_v3_extended_iso8601_roundtrip_reparse),
    TEST_NO_TAG("VCard 3.0 BDAY basic ISO 8601 still works", bday_v3_basic_iso8601_still_works),
    TEST_NO_TAG("VCard 3.0 URL without scheme", url_v3_without_scheme),
    TEST_NO_TAG("VCard 3.0 URL without scheme roundtrip reparse", url_v3_without_scheme_roundtrip_reparse),
    TEST_NO_TAG("VCard 3.0 URL http scheme still works", url_v3_http_scheme_still_works),
    TEST_NO_TAG("VCard 3.0 URL https scheme still works", url_v3_https_scheme_still_works),
    TEST_NO_TAG("VCard 3.0 N with two components", n_v3_component_count_two),
    TEST_NO_TAG("VCard 3.0 N with two components and one trailing semicolon",
                n_v3_component_count_two_trailing_one_semi),
    TEST_NO_TAG("VCard 3.0 N with two components and two trailing semicolons",
                n_v3_component_count_two_trailing_two_semi),
    TEST_NO_TAG("VCard 3.0 N with full five components", n_v3_component_count_full_five),
    TEST_NO_TAG("VCard 3.0 N with all five components filled", n_v3_component_count_all_five_filled),
    TEST_NO_TAG("VCard 3.0 N with only family name, short form", n_v3_component_count_family_only_short_form),
    TEST_NO_TAG("VCard 3.0 N with empty family name and non-empty given name",
                n_v3_component_count_empty_family_nonempty_given),
    TEST_NO_TAG("VCard 3.0 N component count roundtrip reparse", n_v3_component_count_roundtrip_reparse),
    TEST_NO_TAG("VCard 3.0 EMAIL plain, no parameter", email_v3_plain_no_param),
    TEST_NO_TAG("VCard 3.0 EMAIL TYPE=work still works", email_v3_type_work_still_works),
    TEST_NO_TAG("VCard 3.0 EMAIL TYPE=PREF,work still works", email_v3_type_pref_work_still_works),
    TEST_NO_TAG("VCard 3.0 EMAIL X-CN with TYPE, real case", email_v3_x_cn_with_type_real_case),
    TEST_NO_TAG("VCard 3.0 EMAIL TYPE before X-param", email_v3_type_before_x_param),
    TEST_NO_TAG("VCard 3.0 EMAIL two X-params without TYPE", email_v3_two_x_params_without_type),
};

test_suite_t vcard_test_suite = {"VCard", NULL, NULL, NULL, NULL, sizeof(tests) / sizeof(tests[0]), tests, 0, 0};
