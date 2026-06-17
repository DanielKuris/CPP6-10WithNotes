#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "StudentRecord.hpp"
#include "CourseManager.hpp"
#include "StringUtils.hpp"
#include "TypeTraitsUtils.hpp"

#include <vector>
#include <string>

using namespace std;
using namespace registration;

TEST_CASE("Test 1 - Create valid student record")
{
    auto r = createRecord("Dan", 111, 88.0);
    CHECK(getName(r) == "Dan");
    CHECK(getId(r) == 111);
    CHECK(getGrade(r) == doctest::Approx(88.0));
}

TEST_CASE("Test 2 - Student record boundary grade 0")
{
    auto r = createRecord("Zero", 222, 0.0);
    CHECK(getGrade(r) == doctest::Approx(0.0));
}

TEST_CASE("Test 3 - Student record boundary grade 100")
{
    auto r = createRecord("Full", 333, 100.0);
    CHECK(getGrade(r) == doctest::Approx(100.0));
}

TEST_CASE("Test 4 - String upper/lower symmetry")
{
    CHECK(toUpper(toLower("AbC")) == "ABC");
}

TEST_CASE("Test 5 - Trim whitespace")
{
    CHECK(trim("   \t\n  hello  \n\t  ") == "hello");
}

TEST_CASE("Test 6 - Split single element")
{
    auto v = split("single", ',');
    CHECK(v.size() == 1);
}

TEST_CASE("Test 7 - Join empty vector")
{
    vector<string> v;
    CHECK(join(v, "-") == "");
}

TEST_CASE("Test 8 - ReplaceAll overlapping pattern")
{
    CHECK(replaceAll("aaaa", "aa", "b") == "bb");
}

TEST_CASE("Test 9 - CountChar in repeated pattern")
{
    CHECK(countChar("ababa", 'a') == 3);
}

TEST_CASE("Test 10 - Reverse empty string")
{
    CHECK(reverseString("") == "");
}

TEST_CASE("Test 11 - Palindrome simple lowercase")
{
    CHECK(isPalindrome("madam") == true);
}

TEST_CASE("Test 12 - Palindrome case insensitive")
{
    CHECK(isPalindrome("RaCeCaR") == true);
}

TEST_CASE("Test 13 - Palindrome with spaces")
{
    CHECK(isPalindrome("nurses run") == true);
}

TEST_CASE("Test 14 - Numeric trait check int")
{
    CHECK(isNumeric<int>() == true);
}

TEST_CASE("Test 15 - Numeric trait check string")
{
    CHECK(isNumeric<string>() == false);
}

TEST_CASE("Test 16 - Same type check identical")
{
    CHECK(areSameType<int, int>() == true);
}

TEST_CASE("Test 17 - SafeAdd mixed types")
{
    auto v = safeAdd(5, 2.5);
    CHECK(v == doctest::Approx(7.5));
}

TEST_CASE("Test 18 - GetZero types")
{
    CHECK(getZero<int>() == 0);
    CHECK(getZero<string>() == "");
}

TEST_CASE("Test 19 - CourseManager empty course handling")
{
    CourseManager cm;
    cm.createCourse("X");
    CHECK(cm.getEnrollmentCount("X") == 0);
}

TEST_CASE("Test 20 - CourseManager duplicate student safety")
{
    CourseManager cm;

    auto r = createRecord("A", 1, 90);
    cm.addStudent(r);

    CHECK_THROWS(cm.addStudent(r));
}