#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "TypeInfo.hpp"
#include "MySwap.hpp"
#include "Formatter.hpp"
#include "Derivative.hpp"
#include "PhysicsUnits.hpp"
#include "DecltypeUtils.hpp"

#include <string>

using namespace metaengine;

// ================= EDGE / STRUCTURED TESTS =================

TEST_CASE("Test 1 - TypeInfo pointer chain correctness") {
    CHECK(TypeInfo<int*>::is_pointer);
    CHECK(TypeInfo<double*>::is_pointer);
    CHECK(TypeInfo<int*>::size == sizeof(int*));
}

TEST_CASE("Test 2 - TypeInfo unknown struct") {
    struct Unknown {};
    CHECK(TypeInfo<Unknown>::is_numeric == false);
    CHECK(TypeInfo<Unknown>::is_pointer == false);
}

TEST_CASE("Test 3 - TypeInfo string format stability") {
    std::string s = TypeInfo<int>::describe();
    CHECK(s.find("int") != std::string::npos);
}

TEST_CASE("Test 4 - Swap self-reference ") {
    int x = 42;
    mySwap(x, x);
    CHECK(x == 42);
}

TEST_CASE("Test 5 - Swap large integers") {
    int a = 1000000, b = -1000000;
    mySwap(a, b);
    CHECK(a == -1000000);
    CHECK(b == 1000000);
}

TEST_CASE("Test 6 - Swap alternating bool states") {
    bool a = false, b = true;
    mySwap(a, b);
    CHECK(a == true);
    CHECK(b == false);
}

TEST_CASE("Test 7 - Formatter double precision") {
    std::string r = Formatter<double>::format(3.1415926535, 8);
    CHECK(r.find("3.14159265") != std::string::npos);
}

TEST_CASE("Test 8 - Formatter hex boundary check") {
    CHECK(Formatter<int>::formatHex(1) == "0x1");
    CHECK(Formatter<int>::formatHex(0) == "0x0");
}

TEST_CASE("Test 9 - Formatter negative number string") {
    CHECK(Formatter<int>::format(-123) == "-123");
}

TEST_CASE("Test 10 - Formatter boolean toggles") {
    CHECK(Formatter<bool>::formatOnOff(false) == "OFF");
    CHECK(Formatter<bool>::formatOnOff(true) == "ON");
}

TEST_CASE("Test 11 - String formatter whitespace preservation") {
    std::string r = Formatter<std::string>::format("a b");
    CHECK(r == "\"a b\"");
}

TEST_CASE("Test 12 - String uppercase empty edge case") {
    CHECK(Formatter<std::string>::formatUpper("") == "");
}

TEST_CASE("Test 13 - Expression evaluation deep nesting") {
    using E = Add<Mul<Var, Const<2>>, Const<3>>;
    CHECK(E::eval(4) == 11);
}

TEST_CASE("Test 14 - Expression zero multiplication identity") {
    using E = Mul<Var, Const<0>>;
    CHECK(E::eval(999) == 0);
}

TEST_CASE("Test 15 - Power identity exponent 1") {
    using E = Power<Var, 1>;
    CHECK(E::eval(7) == 7);
}

TEST_CASE("Test 16 - Power zero exponent edge case") {
    using E = Power<Var, 0>;
    CHECK(E::eval(999) == 1);
}

TEST_CASE("Test 17 - Derivative constant ") {
    using D = Derive<Const<999>>::type;
    CHECK(D::eval(5) == 0);
}

TEST_CASE("Test 18 - Derivative variable identity") {
    using D = Derive<Var>::type;
    CHECK(D::eval(123) == 1);
}

TEST_CASE("Test 19 - Add derivative structure correctness") {
    using E = Add<Var, Const<5>>;
    using D = Derive<E>::type;
    CHECK(D::eval(10) == 1);
}

TEST_CASE("Test 20 - Mul derivative structural correctness") {
    using E = Mul<Var, Var>;
    using D = Derive<E>::type;
    CHECK(D::eval(3) == 6);
}

TEST_CASE("Test 21 - Physics boundary zero time fall") {
    CHECK(freeFallDistance(0.0) == doctest::Approx(0.0));
}

TEST_CASE("Test 22 - Physics negative temperature symmetry") {
    double a = celsiusToFahrenheit(-40);
    double b = fahrenheitToCelsius(-40);
    CHECK(a == b);
}

TEST_CASE("Test 23 - Physics energy zero mass") {
    CHECK(kineticEnergy(0, 999) == doctest::Approx(0));
}

TEST_CASE("Test 24 - Decltype mixed float dominance") {
    auto r = add(1, 2.5);
    CHECK(r > 3.0);
    CHECK(r < 4.0);
}

TEST_CASE("Test 25 - Decltype max symmetry") {
    CHECK(maxOf(10, 10.0) == 10);
}

TEST_CASE("Test 26 - Decltype min reversed types") {
    CHECK(minOf(5.5, 2) == doctest::Approx(2.0));
}

TEST_CASE("Test 27 - TypeInfo bool correctness edge") {
    CHECK(TypeInfo<bool>::size == sizeof(bool));
}