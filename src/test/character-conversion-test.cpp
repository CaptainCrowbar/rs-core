#include "rs-core/character.hpp"
#include "rs-core/unit-test.hpp"
#include <string>

using namespace RS;
using namespace std::literals;

void test_rs_core_character_string_case_conversion() {

    TEST_EQUAL(ascii_lowercase("Hello World"),  "hello world");
    TEST_EQUAL(ascii_lowercase("hello world"),  "hello world");
    TEST_EQUAL(ascii_lowercase("HELLO WORLD"),  "hello world");
    TEST_EQUAL(ascii_uppercase("Hello World"),  "HELLO WORLD");
    TEST_EQUAL(ascii_uppercase("hello world"),  "HELLO WORLD");
    TEST_EQUAL(ascii_uppercase("HELLO WORLD"),  "HELLO WORLD");

}

void test_rs_core_character_utf() {

    char32_t c;
    std::string s;

    c = U'\0';                  TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\0"s);
    c = U'A';                   TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "A");
    c = U'\u007f';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u007f");
    c = U'\u0080';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u0080");
    c = U'\u00ff';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u00ff");
    c = U'\u0100';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u0100");
    c = U'\u07ff';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u07ff");
    c = U'\u0800';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u0800");
    c = U'\u0fff';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u0fff");
    c = U'\u1000';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\u1000");
    c = U'\ud7ff';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\ud7ff");
    c = char32_t{0xd800};       TEST(! is_usv(c));  s.clear();  TEST(! append_utf8(c, s));  TEST_EQUAL(s, "");
    c = char32_t{0xdfff};       TEST(! is_usv(c));  s.clear();  TEST(! append_utf8(c, s));  TEST_EQUAL(s, "");
    c = U'\ue000';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\ue000");
    c = U'\uffff';              TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\uffff");
    c = U'\U00010000';          TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\U00010000");
    c = U'\U000fffff';          TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\U000fffff");
    c = U'\U00100000';          TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\U00100000");
    c = U'\U0010ffff';          TEST(is_usv(c));    s.clear();  TEST(append_utf8(c, s));    TEST_EQUAL(s, "\U0010ffff");
    c = char32_t{0x11'0000};    TEST(! is_usv(c));  s.clear();  TEST(! append_utf8(c, s));  TEST_EQUAL(s, "");
    c = char32_t{0xffff'ffff};  TEST(! is_usv(c));  s.clear();  TEST(! append_utf8(c, s));  TEST_EQUAL(s, "");

}
