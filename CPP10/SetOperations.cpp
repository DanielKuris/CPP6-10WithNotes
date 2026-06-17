/**
 * @file SetOperations.cpp
 * @brief Implementation of set algorithms using STL set operations.
 */

#include "SetOperations.hpp"

#include <algorithm>
#include <iterator>

using namespace std;

namespace datatools {

// =========================
// Integer set operations
// =========================

vector<int> setUnion(const vector<int>& firstSet,
                     const vector<int>& secondSet) {
    vector<int> resultSet;
    
    // Using std::set_union to compute the union of two sorted sets
    // set_union gets(begin1, end1, begin2, end2, outputBegin)
    // and computes the union of the two sorted ranges, storing the result in the output range
    set_union(firstSet.begin(), firstSet.end(),
              secondSet.begin(), secondSet.end(),
              // Using std::back_inserter to insert the union elements into the resultSet vector
              // back_inserter gets(container) and returns an output iterator that appends to the container
              back_inserter(resultSet));

    return resultSet;
}

vector<int> setIntersection(const vector<int>& firstSet,
                            const vector<int>& secondSet) {
    vector<int> resultSet;
    
    // Using std::set_intersection to compute the intersection of two sorted sets
    // set_intersection gets(begin1, end1, begin2, end2, outputBegin)
    // and computes the intersection of the two sorted ranges, storing the result in the output range
    set_intersection(firstSet.begin(), firstSet.end(),
                     secondSet.begin(), secondSet.end(),
                     // Using std::back_inserter to insert the intersection elements into the resultSet vector
                     // back_inserter gets(container) and returns an output iterator that appends to the container
                     back_inserter(resultSet));

    return resultSet;
}

vector<int> setDifference(const vector<int>& firstSet,
                          const vector<int>& secondSet) {
    vector<int> resultSet;
    // Using std::set_difference to compute the difference of two sorted sets (firstSet - secondSet)
    // set_difference gets(begin1, end1, begin2, end2, outputBegin)
    // and computes the difference of the two sorted ranges, storing the result in the output range
    set_difference(firstSet.begin(), firstSet.end(),
                   secondSet.begin(), secondSet.end(),
                   // Using std::back_inserter to insert the difference elements into the resultSet vector
                   // back_inserter gets(container) and returns an output iterator that appends to the
                   back_inserter(resultSet));

    return resultSet;
}

vector<int> setSymmetricDifference(const vector<int>& firstSet,
                                    const vector<int>& secondSet) {
    vector<int> resultSet;
    // Using std::set_symmetric_difference to compute the symmetric difference of two sorted sets
    // set_symmetric_difference gets(begin1, end1, begin2, end2, outputBegin) 
    // and computes the symmetric difference of the two sorted ranges,
    // storing the result in the output range
    set_symmetric_difference(firstSet.begin(), firstSet.end(),
                             secondSet.begin(), secondSet.end(),
                             // Using std::back_inserter to insert the symmetric difference elements into the resultSet vector
                             // back_inserter gets(container) and returns an output iterator that appends to the container
                             back_inserter(resultSet));

    return resultSet;
}

vector<int> mergeSorted(const vector<int>& firstSet,
                        const vector<int>& secondSet) {
    vector<int> resultSet;
    // Using std::merge to merge two sorted vectors into one sorted vector (keeps duplicates)
    // merge gets(begin1, end1, begin2, end2, outputBegin)
    // and merges the two sorted ranges into a single sorted range, storing the result in the output range
    merge(firstSet.begin(), firstSet.end(),
          secondSet.begin(), secondSet.end(),
          // Using std::back_inserter to insert the merged elements into the resultSet vector
          // back_inserter gets(container) and returns an output iterator that appends to the container
          back_inserter(resultSet));

    return resultSet;
}

bool includes(const vector<int>& firstSet,
              const vector<int>& subset) {
    // Using std::includes to check if the first set includes all elements of the second set
    // includes gets(begin1, end1, begin2, end2) and returns true
    // if every element in the second sorted range is also present in the first sorted range
    return includes(firstSet.begin(), firstSet.end(),
                    subset.begin(), subset.end());
}

// =========================
// String set operations
// =========================

vector<string> setUnionStr(const vector<string>& firstSet,
                           const vector<string>& secondSet) {
    vector<string> resultSet;
    // Using std::set_union to compute the union of two sorted sets of strings
    // set_union gets(begin1, end1, begin2, end2, outputBegin)
    // and computes the union of the two sorted ranges, storing the result in the output range
    set_union(firstSet.begin(), firstSet.end(),
              secondSet.begin(), secondSet.end(),
              // Using std::back_inserter to insert the union elements into the resultSet vector
              // back_inserter gets(container) and returns an output iterator that appends to the container
              back_inserter(resultSet));

    return resultSet;
}

vector<string> setIntersectionStr(const vector<string>& firstSet,
                                  const vector<string>& secondSet) {
    vector<string> resultSet;

    // Using std::set_intersection to compute the intersection of two sorted sets of strings
    // set_intersection gets(begin1, end1, begin2, end2, outputBegin)
    // and computes the intersection of the two sorted ranges, storing the result in the output range
    set_intersection(firstSet.begin(), firstSet.end(),
                     secondSet.begin(), secondSet.end(),
                    // Using std::back_inserter to insert the intersection elements into the resultSet vector   
                    // back_inserter gets(container) and returns an output iterator that appends to the container
                     back_inserter(resultSet));

    return resultSet;
}

} // namespace datatools