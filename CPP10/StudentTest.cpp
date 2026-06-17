/**
 * @file StudentTest.cpp
 * @brief Additional student tests (20+ unique cases) for STL assignment coverage.
 */

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "DataProcessor.hpp"
#include "TextAnalyzer.hpp"
#include "SetOperations.hpp"
#include "AlgorithmShowcase.hpp"

#include <sstream>
#include <vector>
#include <string>

using namespace datatools;

TEST_CASE("Test 1 - empty DataProcessor") {
    DataProcessor dp;
    CHECK(dp.size() == 0);
    CHECK(dp.empty());
}

TEST_CASE("Test 2 - sum negative values") {
    DataProcessor dp({-1, -2, -3});
    CHECK(dp.sum() == doctest::Approx(-6));
}

TEST_CASE("Test 3 - product with zero") {
    DataProcessor dp({2, 0, 5});
    CHECK(dp.product() == doctest::Approx(0));
}

TEST_CASE("Test 4 - findIf boundary") {
    DataProcessor dp({1, 2, 3, 4});
    // Using Lambda to find the first element equal to 4
    CHECK(dp.findIf([](double x) { return x == 4; }) == doctest::Approx(4));
}

TEST_CASE("Test 5 - transform size preservation") {
    DataProcessor dp({1, 2, 3});
    auto out = dp.transformed([](double x) { return x * 2; });
    CHECK(out.size() == 3);
}

TEST_CASE("Test 6 - filter removes all") {
    DataProcessor dp({1, 2, 3});
    auto out = dp.filter([](double) { return false; });
    CHECK(out.empty());
}

TEST_CASE("Test 7 - replaceIf no match") {
    DataProcessor dp({1, 2, 3});
    dp.replaceIf([](double x) { return x > 100; }, 0);
    CHECK(dp.getData() == std::vector<double>({1, 2, 3}));
}

TEST_CASE("Test 8 - stablePartition all true") {
    DataProcessor dp({1, 2, 3});
    int count = dp.stablePartition([](double) { return true; });
    CHECK(count == 3);
}

TEST_CASE("Test 9 - stablePartition all false") {
    DataProcessor dp({1, 2, 3});
    int count = dp.stablePartition([](double) { return false; });
    CHECK(count == 0);
}

TEST_CASE("Test 10 - reverse idempotence") {
    DataProcessor dp({1, 2, 3});
    dp.reverse();
    dp.reverse();
    CHECK(dp.getData() == std::vector<double>({1, 2, 3}));
}

TEST_CASE("Test 11 - rotate full cycle") {
    DataProcessor dp({1, 2, 3});
    dp.rotate(3);
    CHECK(dp.getData() == std::vector<double>({1, 2, 3}));
}

TEST_CASE("Test 12 - TextAnalyzer empty input") {
    TextAnalyzer ta("");
    CHECK(ta.countVowels() == 0);
    CHECK(ta.getWords().empty());
}

TEST_CASE("Test 13 - digits only") {
    TextAnalyzer ta("12345");
    CHECK(ta.countDigits() == 5);
    CHECK(ta.countVowels() == 0);
}

TEST_CASE("Test 14 - word frequency case handling") {
    TextAnalyzer ta("The the THE");
    auto freq = ta.getWordFrequency();
    CHECK(freq["the"] == 3);
}

TEST_CASE("Test 15 - longest word tie") {
    TextAnalyzer ta("aa bbbb cccc");
    std::string longest = ta.longestWord();
    CHECK((longest == "bbbb" || longest == "cccc"));
}

TEST_CASE("Test 16 - shortest word single char") {
    TextAnalyzer ta("I am here");
    CHECK(ta.shortestWord() == "I");
}

TEST_CASE("Test 17 - set intersection empty") {
    auto res = setIntersection({1, 2}, {3, 4});
    CHECK(res.empty());
}

TEST_CASE("Test 18 - symmetric difference disjoint") {
    auto res = setSymmetricDifference({1, 2}, {3, 4});
    CHECK(res.size() == 4);
}

TEST_CASE("Test 19 - merge sorted ordering") {
    auto res = mergeSorted({1, 4}, {2, 3});
    CHECK(res == std::vector<int>({1, 2, 3, 4}));
}

TEST_CASE("Test 20 - dot product mismatch throws") {
    CHECK_THROWS_AS(dotProduct({1, 2}, {1}), std::invalid_argument);
}