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
};

test_suite_t vcard_test_suite = {"VCard", NULL, NULL, NULL, NULL, sizeof(tests) / sizeof(tests[0]), tests, 0, 0};
