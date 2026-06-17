/**
 * @file SetOperations.hpp
 * @brief Set-based algorithms using STL set operations.
 */

#ifndef SETOPERATIONS_HPP
#define SETOPERATIONS_HPP

#include <vector>
#include <string>

namespace datatools {

// =========================
// Integer set operations
// =========================

// Computes union of two sorted sets
std::vector<int> setUnion(const std::vector<int>& firstSet,
                          const std::vector<int>& secondSet);

// Computes intersection of two sorted sets
std::vector<int> setIntersection(const std::vector<int>& firstSet,
                                 const std::vector<int>& secondSet);

// Computes difference (first - second)
std::vector<int> setDifference(const std::vector<int>& firstSet,
                               const std::vector<int>& secondSet);

// Computes symmetric difference between two sets
std::vector<int> setSymmetricDifference(const std::vector<int>& firstSet,
                                         const std::vector<int>& secondSet);

// Merges two sorted vectors into one sorted vector (keeps duplicates)
std::vector<int> mergeSorted(const std::vector<int>& firstSet,
                             const std::vector<int>& secondSet);

// Checks if first set includes all elements of second set
bool includes(const std::vector<int>& firstSet,
              const std::vector<int>& subset);

// =========================
// String set operations
// =========================

// Union for string sets
std::vector<std::string> setUnionStr(const std::vector<std::string>& firstSet,
                                     const std::vector<std::string>& secondSet);

// Intersection for string sets
std::vector<std::string> setIntersectionStr(const std::vector<std::string>& firstSet,
                                            const std::vector<std::string>& secondSet);

} // namespace datatools

#endif