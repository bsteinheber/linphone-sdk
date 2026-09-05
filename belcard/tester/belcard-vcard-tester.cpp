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
    TEST_NO_TAG("VCard 3.0 EMAIL plain, no parameter", email_v3_plain_no_param),
    TEST_NO_TAG("VCard 3.0 EMAIL TYPE=work still works", email_v3_type_work_still_works),
    TEST_NO_TAG("VCard 3.0 EMAIL TYPE=PREF,work still works", email_v3_type_pref_work_still_works),
    TEST_NO_TAG("VCard 3.0 EMAIL X-CN with TYPE, real case", email_v3_x_cn_with_type_real_case),
    TEST_NO_TAG("VCard 3.0 EMAIL TYPE before X-param", email_v3_type_before_x_param),
    TEST_NO_TAG("VCard 3.0 EMAIL two X-params without TYPE", email_v3_two_x_params_without_type),
};

test_suite_t vcard_test_suite = {"VCard", NULL, NULL, NULL, NULL, sizeof(tests) / sizeof(tests[0]), tests, 0, 0};
