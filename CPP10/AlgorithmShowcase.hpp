/**
 * @file AlgorithmShowcase.hpp
 * @brief Demonstrates STL algorithms: permutations, IO iterators, numeric utilities, erase-remove idiom.
 */

#ifndef ALGORITHMSHOWCASE_HPP
#define ALGORITHMSHOWCASE_HPP

#include <vector>
#include <iostream>
#include <functional>

namespace datatools {

// =========================
// Permutations
// =========================

// Generates all permutations of a given vector
std::vector<std::vector<int>> allPermutations(std::vector<int> values);

// Applies next permutation step; returns false if wrapped around
bool nextPermutation(std::vector<int>& values);

// Applies previous permutation step; returns false if wrapped around
bool prevPermutation(std::vector<int>& values);

// =========================
// IO Iterators
// =========================

// Prints container using ostream_iterator
void printWithIterator(const std::vector<int>& values,
                       std::ostream& outputStream,
                       const std::string& delimiter = " ");

// Prints doubles using ostream_iterator
void printDoublesWithIterator(const std::vector<double>& values,
                              std::ostream& outputStream,
                              const std::string& delimiter = " ");

// Reads integers from input stream using istream_iterator
std::vector<int> readFromStream(std::istream& inputStream);

// Prints filtered values using ostream_iterator
void printFiltered(const std::vector<int>& values,
                   std::ostream& outputStream,
                   std::function<bool(int)> predicate,
                   const std::string& delimiter = " ");

// =========================
// Numeric algorithms
// =========================

// Generates sequence using iota-like behavior
std::vector<int> generateSequence(size_t count, int startValue);

// Computes running total (prefix sum)
std::vector<int> runningTotal(const std::vector<int>& values);

// Computes dot product
int dotProduct(const std::vector<int>& firstVector,
               const std::vector<int>& secondVector);

// =========================
// Erase-remove idiom
// =========================

// Removes all occurrences of value and returns number removed
int eraseValue(std::vector<int>& values, int value);

// Removes elements matching predicate and returns count removed
int eraseIf(std::vector<int>& values, std::function<bool(int)> predicate);

// Removes consecutive duplicates (in-place)
void uniqueInPlace(std::vector<int>& values);

} // namespace datatools

#endif