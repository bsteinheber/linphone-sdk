/*
    belcard-addressing-tester.cpp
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

using namespace ::std;
using namespace ::belcard;

static void adr_property(void) {
	test_property<BelCardAddress>(
	    "ADR;TYPE=work:;;34 avenue de l'Europe\\,le Trident bat D;GRENOBLE;;38100;FRANCE\r\n");
}

// vCard 3.0 ADR serialization: getValue() holds the whole ADR-value as one flat, already-unescaped
// string (v3's grammar funnels ADR-VALUE through the generic setValue()/getValue() collector, not
// per-component collectors). BelCardAddress::serialize()'s v3 branch used to write that string back
// out completely unescaped, which is invalid vCard3 for any component containing a comma/semicolon/
// backslash and made a parse/serialize/reparse cycle lose the value entirely for such a component.
// It now splits on the (up to 6) raw ';' separators and escapes each of the up to 7 pieces
// individually, so the structural ';' stay raw while component content gets escaped.
//
// These construct the BelCardAddress directly (BelCard::createV3<...>(), setValue()) rather than
// via BelCardAddress::parse()/test_property(): serialize() is tested here as a unit in isolation
// from parsing, so this needs neither the vCard3 text-value grammar fix (a raw backslash in
// text-value isn't parseable today - see fix/vcard3-escaped-comma-in-adr) nor
// BelCardParser::getInstance()'s process-wide v3/v4 singleton.

static void adr_v3_serialize_escapes_content_keeps_structure(void) {
	shared_ptr<BelCardAddress> addr = BelCard::createV3<BelCardAddress>();
	addr->setValue(";;Foo, Bar;Berlin;;12345;Germany");

	ostringstream out;
	addr->serialize(out);
	BC_ASSERT_EQUAL(out.str().compare("ADR:;;Foo\\, Bar;Berlin;;12345;Germany\r\n"), 0, int, "%d");
}

static void adr_v3_serialize_seven_components_no_special_chars(void) {
	// Real, anonymized mailbox.org/Open-Xchange address (7 components, nothing to escape):
	// structural separators must stay raw '; ' and the value must come out unchanged.
	shared_ptr<BelCardAddress> addr = BelCard::createV3<BelCardAddress>();
	addr->setValue(";;Monikastr. 8;München;;81827;Deutschland");

	ostringstream out;
	addr->serialize(out);
	BC_ASSERT_EQUAL(out.str().compare("ADR:;;Monikastr. 8;München;;81827;Deutschland\r\n"), 0, int, "%d");
}

static void adr_v3_serialize_fewer_than_seven_components(void) {
	shared_ptr<BelCardAddress> addr = BelCard::createV3<BelCardAddress>();
	addr->setValue(";;Osterfeldweg 4b");

	ostringstream out;
	addr->serialize(out);
	BC_ASSERT_EQUAL(out.str().compare("ADR:;;Osterfeldweg 4b\r\n"), 0, int, "%d");
}

static void adr_v3_serialize_never_emits_more_than_seven_components(void) {
	// A component whose content already held a literal ';' (e.g. from a value that came from
	// unescaping an originally-escaped "\;") cannot be told apart, at this point, from a genuine
	// structural separator - that distinction is lost the moment the flat value was unescaped.
	// serialize() must still never emit more than 7 output components: the 7th piece absorbs
	// everything from the 6th separator onward as one (fully escaped) component instead of
	// splitting further.
	shared_ptr<BelCardAddress> addr = BelCard::createV3<BelCardAddress>();
	addr->setValue(";;Suite 100; Building A;Berlin;;12345;Germany");

	ostringstream out;
	addr->serialize(out);
	BC_ASSERT_EQUAL(
	    out.str().compare("ADR:;;Suite 100; Building A;Berlin;;12345\\;Germany\r\n"), 0, int, "%d");
}

static test_t tests[] = {
    TEST_NO_TAG("Adr", adr_property),
    TEST_NO_TAG("Adr v3 serialize escapes content keeps structure", adr_v3_serialize_escapes_content_keeps_structure),
    TEST_NO_TAG("Adr v3 serialize seven components no special chars",
                adr_v3_serialize_seven_components_no_special_chars),
    TEST_NO_TAG("Adr v3 serialize fewer than seven components", adr_v3_serialize_fewer_than_seven_components),
    TEST_NO_TAG("Adr v3 serialize never emits more than seven components",
                adr_v3_serialize_never_emits_more_than_seven_components),
};

test_suite_t vcard_addressing_properties_test_suite = {

    "Addressing", NULL, NULL, NULL, NULL, sizeof(tests) / sizeof(tests[0]), tests, 0, 0};
