/**
 * @file AlgorithmShowcase.cpp
 * @brief Implementation of STL algorithm demonstrations.
 */

#include "AlgorithmShowcase.hpp"

#include <algorithm>
#include <numeric>
#include <iterator>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace datatools {

// =========================
// Permutations
// =========================

vector<vector<int>> allPermutations(vector<int> values) {
    vector<vector<int>> resultPermutations;

    // Using std::sort to ensure we start with the lowest lexicographical order
    // Sort gets(begin, end) and rearranges the elements in ascending order
    // It is necessary to sort before generating permutations to ensure we get all unique permutations
    sort(values.begin(), values.end());

    // Using std::next_permutation to generate all permutations 
    // next_permutation gets(begin, end) and rearranges the elements to the next lexicographically greater permutation
    // ie; if the current order is 1, 2, 3, it will change it to 1, 3, 2.
    // If the current order is 3, 2, 1, it will wrap around to 1, 2, 3 and return false
    do {
        resultPermutations.push_back(values);
    } while (next_permutation(values.begin(), values.end()));

    return resultPermutations;
}

bool nextPermutation(vector<int>& values) {
    // Using std::next_permutation to rearrange the elements to the next lexicographically greater permutation
    // next_permutation gets(begin, end) and rearranges the elements 
    return next_permutation(values.begin(), values.end());
}

bool prevPermutation(vector<int>& values) {
    // Using std::prev_permutation to rearrange the elements to the previous lexicographically smaller permutation
    // prev_permutation gets(begin, end) and rearranges the elements 
    // ie; if the current order is 1, 2, 3, it will change it to 3, 2, 1.
    return prev_permutation(values.begin(), values.end());
}

// =========================
// IO Iterators
// =========================

void printWithIterator(const vector<int>& values,
                       ostream& outputStream,
                       const string& delimiter) {
    // Using std::copy with ostream_iterator to print the values to the output stream
    // copy gets(begin, end) and copies the elements to the output stream using the provided delimiter
    copy(values.begin(), values.end(),
         ostream_iterator<int>(outputStream, delimiter.c_str()));
}

void printDoublesWithIterator(const vector<double>& values,
                              ostream& outputStream,
                              const string& delimiter) {
    // Using std::copy with ostream_iterator to print the double values to the output stream
    // copy gets(begin, end) and copies the elements to the output stream using the provided delimiter
    copy(values.begin(), values.end(),
         ostream_iterator<double>(outputStream, delimiter.c_str()));
}

vector<int> readFromStream(istream& inputStream) {
    vector<int> resultValues;

    // Using istream_iterator to read integers from the input stream
    // istream_iterator gets(inputStream) and reads integers from the input stream until it reaches the end of the stream
    istream_iterator<int> inputIterator(inputStream);
    istream_iterator<int> endIterator;

    // Using std::copy with back_inserter to read the values into the result vector
    // copy gets(begin, end) and copies the elements from the input stream to the result vector
    // back_inserter is used to insert the elements at the end of the result vector
    copy(inputIterator, endIterator, back_inserter(resultValues));

    return resultValues;
}

void printFiltered(const vector<int>& values,
                   ostream& outputStream,
                   function<bool(int)> predicate,
                   const string& delimiter) {
    // Using std::copy_if with ostream_iterator to print the filtered values to the output stream
    // copy_if gets(begin, end) and copies the elements that satisfy the predicate
    // to the output stream using the provided delimiter
    // ostream_iterator is used to print the values to the output stream with the specified delimiter
    copy_if(values.begin(), values.end(),
            ostream_iterator<int>(outputStream, delimiter.c_str()),
            predicate);
}

// =========================
// Numeric algorithms
// =========================

vector<int> generateSequence(size_t count, int startValue) {
    vector<int> resultValues(count);

    // Using std::iota to generate a sequence of integers starting from startValue
    // iota gets(begin, end, startValue) and fills the range with sequentially increasing values starting from startValue
    iota(resultValues.begin(), resultValues.end(), startValue);

    return resultValues;
}

vector<int> runningTotal(const vector<int>& values) {
    vector<int> resultValues(values.size());

    // Using std::partial_sum to compute the running total (prefix sum) of the input values
    // partial_sum gets(begin, end, resultBegin) and computes the running total of the
    // input values and stores the result in the result vector
    partial_sum(values.begin(), values.end(), resultValues.begin());

    return resultValues;
}

int dotProduct(const vector<int>& firstVector,
               const vector<int>& secondVector) {
    if (firstVector.size() != secondVector.size()) {
        throw invalid_argument("Vector size mismatch");
    }

    // Using std::inner_product to compute the dot product of the two vectors
    // inner_product gets(begin1, end1, begin2, init) and computes the
    // dot product of the two vectors by multiplying corresponding elements and summing them up
    return inner_product(firstVector.begin(), firstVector.end(),
                         secondVector.begin(), 0);
}

// =========================
// Erase-remove idiom
// =========================

int eraseValue(vector<int>& values, int value) {
    // Using std::remove to move all elements that are not equal to the value to the front of the vector
    // remove gets(begin, end, value) and rearranges the elements in the vector such
    // that all elements that are not equal to the value are moved to the front of the vector
    auto newEndIterator = remove(values.begin(), values.end(), value);

    // Using std::distance to calculate the number of elements removed
    // distance gets(begin, end) and returns the number of elements between the two iterators
    int removedCount = static_cast<int>(distance(newEndIterator, values.end()));

    // Using vector::erase to remove the selected elements from the vector
    // erase gets(begin, end) and removes the elements in the specified range
    values.erase(newEndIterator, values.end());

    return removedCount;
}

int eraseIf(vector<int>& values, function<bool(int)> predicate) {
    // Using std::remove_if to move all elements that do not satisfy the predicate 
    // remove_if gets(begin, end, predicate) and rearranges the elements in the vector such
    // that all elements that do not satisfy the predicate are moved to the front of the vector
    auto newEndIterator = remove_if(values.begin(), values.end(), predicate);

    int removedCount = static_cast<int>(distance(newEndIterator, values.end()));

    // Using vector::erase to remove the selected elements from the vector
    // erase gets(begin, end) and removes the elements in the specified range
    values.erase(newEndIterator, values.end());

    return removedCount;
}

void uniqueInPlace(vector<int>& values) {
    // Using std::unique to remove consecutive duplicates from the vector
    // unique gets(begin, end) and rearranges the elements in the vector such that
    // each unique element appears only once in the front of the vector, and returns an iterator
    // to the new end of the vector after removing duplicates
    auto newEndIterator = unique(values.begin(), values.end());

    // Using vector::erase to remove the selected elements from the vector
    // erase gets(begin, end) and removes the elements in the specified range
    values.erase(newEndIterator, values.end());
}

} // namespace datatools