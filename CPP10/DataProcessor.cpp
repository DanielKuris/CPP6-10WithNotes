/**
 * @file DataProcessor.cpp
 * @brief Implementation of DataProcessor using STL algorithms.
 */

#include "DataProcessor.hpp"

#include <algorithm>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <iterator>

using namespace std;

namespace datatools {

// =========================
// Constructors and assignments
// =========================

// Default constructor: creates empty dataset
DataProcessor::DataProcessor() = default;

// Copy constructor given vector: initializes dataset with given values
DataProcessor::DataProcessor(const vector<double>& inputData)
    : data(inputData) {}

// Initializer list constructor: initializes dataset with given values (to fix ambiguity with vector constructor)
// Use case: DataProcessor dp{1.0, 2.0, 3.0}; (fixes test ambiguity with vector constructor)
DataProcessor::DataProcessor(std::initializer_list<double> inputData)
    : data(inputData) {}

// Iota-style constructor: generates sequence [start, start+count)
DataProcessor::DataProcessor(size_t elementCount, double startValue) {
    data.resize(elementCount);
    // Using std::iota to fill the vector with a sequence starting from startValue
    iota(data.begin(), data.end(), startValue);
}

// Copy constructor from another DataProcessor
DataProcessor::DataProcessor(const DataProcessor& otherProcessor)
    : data(otherProcessor.data) {}

// Move constructor
DataProcessor::DataProcessor(DataProcessor&& otherProcessor) noexcept
    : data(std::move(otherProcessor.data)) {}

// Copy assignment operator
DataProcessor& DataProcessor::operator=(const DataProcessor& otherProcessor) {
    if (this != &otherProcessor) {
        data = otherProcessor.data;
    }
    return *this;
}

// Move assignment operator
DataProcessor& DataProcessor::operator=(DataProcessor&& otherProcessor) noexcept {
    if (this != &otherProcessor) {
        data = std::move(otherProcessor.data);
    }
    return *this;
}

// Destructor
DataProcessor::~DataProcessor() = default;

// =========================
// Getters and basic queries
// =========================

size_t DataProcessor::size() const {
    return data.size();
}

bool DataProcessor::empty() const {
    return data.empty();
}

const vector<double>& DataProcessor::getData() const {
    return data;
}

// =========================
// Numeric operations
// =========================

double DataProcessor::sum() const {
    // Using std::accumulate to compute the sum of all elements
    // Accumulate gets(begin, end, initialValue) and returns the total sum
    return accumulate(data.begin(), data.end(), 0.0);
}

double DataProcessor::product() const {
    // Using std::accumulate to compute the product of all elements
    // Accumulate gets(begin, end, initialValue) and returns the total product
    return accumulate(
        data.begin(),
        data.end(),
        1.0,
        // Lambda function to multiply accumulated value with current value
        [](double accumulatedValue, double currentValue) {
            return accumulatedValue * currentValue;
        }
    );
}

double DataProcessor::average() const {
    if (data.empty()) {
        throw invalid_argument("Cannot compute average of empty dataset");
    }
    return sum() / static_cast<double>(data.size());
}

double DataProcessor::min() const {
    if (data.empty()) {
        throw invalid_argument("Empty dataset");
    }
    // Using std::min_element to find the smallest element in the dataset
    // min_element gets(begin, end) and returns an iterator to the smallest element
    return *min_element(data.begin(), data.end());
}

double DataProcessor::max() const {
    if (data.empty()) {
        throw invalid_argument("Empty dataset");
    }
    // Using std::max_element to find the largest element in the dataset
    // max_element gets(begin, end) and returns an iterator to the largest element
    return *max_element(data.begin(), data.end());
}

// =========================
// Sorting operations
// =========================

void DataProcessor::sort() {
    // Using std::sort to sort the dataset in ascending order
    // sort gets(begin, end) and sorts the elements in-place
    std::sort(data.begin(), data.end());
}


void DataProcessor::partialSort(size_t elementCount) {
    if (elementCount > data.size()) {
        elementCount = data.size();
    }
    // Using std::partial_sort to sort the first elementCount elements in ascending order
    // partial_sort gets(begin, middle, end) and sorts the range [begin, middle
    // Using std::ptrdiff_t to ensure the correct type for pointer arithmetic with iterators
    std::partial_sort(data.begin(), data.begin() + static_cast<std::ptrdiff_t>(elementCount), data.end());
}

void DataProcessor::nthElement(size_t index) {
    if (index >= data.size()) {
        return;
    }
    // Using std::nth_element to place the element at index in its correct sorted position
    // nth_element gets(begin, nth, end) and rearranges the elements so that the
    // element at nth is the one that would be in that position in a fully sorted array
    // Using std::ptrdiff_t to ensure the correct type for pointer arithmetic with iterators
    std::nth_element(data.begin(), data.begin() + static_cast<std::ptrdiff_t>(index), data.end());
}

// =========================
// Transform operations
// =========================

DataProcessor DataProcessor::partialSums() const {
    DataProcessor resultProcessor(*this);
    // Using std::partial_sum to compute the prefix sums of the dataset
    // partial_sum gets(begin, end, outputBegin) and computes the prefix sums, storing
    // the results in the output range
    std::partial_sum(data.begin(), data.end(), resultProcessor.data.begin());
    return resultProcessor;
}

// =========================
// Structure modifying
// =========================



void DataProcessor::unique() {
    // Using std::unique to remove consecutive duplicates from the dataset
    // unique gets(begin, end) and moves unique elements to the front of the range,
    // returning an iterator to the new end of the range
    auto newEndIterator = std::unique(data.begin(), data.end());
    data.erase(newEndIterator, data.end());
}

void DataProcessor::reverse() {
    // Using std::reverse to reverse the order of elements in the dataset
    // reverse gets(begin, end) and reverses the order of elements in-place
    std::reverse(data.begin(), data.end());
}

void DataProcessor::rotate(size_t rotationCount) {
    if (!data.empty()) {
        rotationCount %= data.size();
        // Using std::rotate to rotate the dataset by a given number of positions
        // rotate gets(begin, middle, end) and rotates the elements in the range so that
        // the element at middle becomes the first element of the new range
        // Using std::ptrdiff_t to ensure the correct type for pointer arithmetic with iterators
        std::rotate(data.begin(), data.begin() + static_cast<std::ptrdiff_t>(rotationCount), data.end());
    }
}





// =========================
// Numeric algorithms
// =========================

double DataProcessor::innerProduct(const DataProcessor& otherProcessor) const {
    if (data.size() != otherProcessor.data.size()) {
        throw invalid_argument("Size mismatch in inner product");
    }
    // Using std::inner_product to compute the dot product with another dataset
    // inner_product gets(begin1, end1, begin2, initialValue) and computes
    // the sum of the products of corresponding elements from the two ranges, starting with initialValue
    return std::inner_product(
        data.begin(),
        data.end(),
        otherProcessor.data.begin(),
        0.0
    );
}

// =========================
// Output
// =========================

std::string DataProcessor::toString(const std::string& delimiter) const {
    ostringstream outputStream;

    for (size_t elementIndex = 0; elementIndex < data.size(); ++elementIndex) {
        outputStream << data[elementIndex];

        if (elementIndex + 1 < data.size()) {
            outputStream << delimiter;
        }
    }

    return outputStream.str();
}

} // namespace datatools