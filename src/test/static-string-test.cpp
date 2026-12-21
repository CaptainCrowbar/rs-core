#include "rs-core/static-string.hpp"
#include "rs-core/unit-test.hpp"
#include <concepts>
#include <format>

using namespace RS;

namespace {

    template <StaticString S>
    struct Alpha {
        static auto get() { return S.str(); }
    };

}

void test_rs_core_static_string() {

    StaticString abc {"abc"};
    StaticString xyz {"xyz"};
    StaticString wxyz {"wxyz"};

    TEST_EQUAL(abc.length,   3u);
    TEST_EQUAL(wxyz.length,  4u);
    TEST_EQUAL(abc.size(),   3u);
    TEST_EQUAL(wxyz.size(),  4u);

    TEST_EQUAL(abc.str(),                         "abc");
    TEST_EQUAL(wxyz.str(),                        "wxyz");
    TEST_EQUAL(std::format("{}", abc),            "abc");
    TEST_EQUAL(std::format("{}", wxyz),           "wxyz");
    TEST_EQUAL(std::format("{:?}", abc),          R"("abc")");
    TEST_EQUAL(std::format("{:?}", wxyz),         R"("wxyz")");
    TEST_EQUAL(std::format("{:?}", abc.view()),   R"("abc")");
    TEST_EQUAL(std::format("{:?}", wxyz.view()),  R"("wxyz")");
    TEST_EQUAL(Alpha<"abc">{}.get(),              "abc");
    TEST_EQUAL(Alpha<"wxyz">{}.get(),             "wxyz");

    TEST((std::same_as<decltype(abc),    decltype(xyz)>));
    TEST((! std::same_as<decltype(abc),  decltype(wxyz)>));

    TEST((std::same_as<Alpha<"abc">,    Alpha<"abc">>));
    TEST((! std::same_as<Alpha<"abc">,  Alpha<"xyz">>));

    TEST(abc == abc);
    TEST(abc != xyz);
    TEST(abc != wxyz);
    TEST(abc < xyz);
    TEST(abc < wxyz);
    TEST(wxyz < xyz);

}
