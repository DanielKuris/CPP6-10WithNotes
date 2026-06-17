/**
 * @file DataProcessor.hpp
 * @brief Data processing utilities using STL algorithms.
 */

#ifndef DATAPROCESSOR_HPP
#define DATAPROCESSOR_HPP

#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace datatools {

class DataProcessor {
private:
    std::vector<double> data;

public:
    // =========================
    // Constructors and assignment
    // =========================

    // Default constructor: creates empty dataset
    DataProcessor();

    // Copy constructor from vector: initializes dataset with given values
    DataProcessor(const std::vector<double>& inputData);

    // Initializer list constructor: initializes dataset with given values (to fix ambiguity with vector constructor)
    DataProcessor(std::initializer_list<double> inputData);

    // Iota-style constructor: generates sequence [start, start+count)
    DataProcessor(size_t elementCount, double startValue);

    // Copy constructor from another DataProcessor
    DataProcessor(const DataProcessor& otherProcessor);

    // Move constructor
    DataProcessor(DataProcessor&& otherProcessor) noexcept;

    // Copy assignment operator
    DataProcessor& operator=(const DataProcessor& otherProcessor);

    // Move assignment operator
    DataProcessor& operator=(DataProcessor&& otherProcessor) noexcept;

    // Destructor
    ~DataProcessor();

    // =========================
    // Getters and basic queries
    // =========================

    // Returns number of elements in dataset
    size_t size() const;

    // Checks if dataset is empty
    bool empty() const;

    // Returns read-only access to internal dataset
    const std::vector<double>& getData() const;

    // =========================
    // Numeric operations
    // =========================

    // Computes sum of all elements using accumulation
    double sum() const;

    // Computes product of all elements
    double product() const;

    // Computes arithmetic mean of dataset
    double average() const;

    // Returns smallest element (throws if empty)
    double min() const;

    // Returns largest element (throws if empty)
    double max() const;

    // =========================
    // Query algorithms
    // =========================

    // Note: implemented inline because they are templates and need to be defined in the header to avoid linker errors

    // Counts elements satisfying given condition
    template<typename Predicate>
    int countIf(Predicate condition) {
        // Using std::count_if to count the number of elements that satisfy the given condition
        // count_if gets(begin, end, condition) and returns the number of elements in the range that satisfy the condition
        return std::count_if(data.begin(), data.end(), condition);
    }

    // Checks if all elements satisfy condition
    template<typename Predicate>
    bool allOf(Predicate condition) {
        // Using std::all_of to check if all elements in the dataset satisfy the given condition
        // all_of gets(begin, end, condition) and returns true if all elements in the
        // range satisfy the condition, and false otherwise
        return std::all_of(data.begin(), data.end(), condition);
    }

    // Checks if any element satisfies condition
    template<typename Predicate>
    bool anyOf(Predicate condition) {
        // Using std::any_of to check if any element in the dataset satisfies the given condition
        // any_of gets(begin, end, condition) and returns true if any element in the
        // range satisfies the condition, and false otherwise
        return std::any_of(data.begin(), data.end(), condition);
    }

    // Checks if no element satisfies condition
    template<typename Predicate>
    bool noneOf(Predicate condition) {
        // Using std::none_of to check if no element in the dataset satisfies the given condition
        // none_of gets(begin, end, condition) and returns true if no element in the
        // range satisfies the condition, and false otherwise
        return std::none_of(data.begin(), data.end(), condition);
    }

    // Returns first element satisfying condition (throws if none found)
    template<typename Predicate>
    double findIf(Predicate condition) {
        // Using std::find_if to find the first element in the dataset that satisfies the given condition
        // find_if gets(begin, end, condition) and returns an iterator to the first element
        // in the range that satisfies the condition, or end if no such element is found
        auto it = std::find_if(data.begin(), data.end(), condition);
        if (it == data.end()) {
            throw std::invalid_argument("No matching element found");
        }
        return *it;
    }

    // =========================
    // Sorting operations
    // =========================

    // Sorts data in ascending order
    void sort();

    // Sorts data using custom comparator
    template<typename Comparator>
    void sort(Comparator compareFunction) {
        // Using std::sort with a custom comparator to sort the dataset
        // sort gets(begin, end, compareFunction) and sorts the elements in-place
        std::sort(data.begin(), data.end(), compareFunction);
    }

    // Partially sorts first k elements
    void partialSort(size_t elementCount);

    // Places nth element in correct sorted position
    void nthElement(size_t index);

    // =========================
    // Transform operations
    // =========================

    // Applies transformation to all elements in-place
    template<typename Function>
    void applyTransform(Function transformFunction) {
        // Using std::transform to apply the transformation function to all elements in-place
        // transform gets(begin, end, outputBegin, transformFunction) and applies the function to
        // each element, storing the result in the output range
        std::transform(data.begin(), data.end(), data.begin(), transformFunction);
    }

    // Returns a new transformed dataset without modifying original
    template<typename Function>
    DataProcessor transformed(Function transformFunction) const {
        DataProcessor resultProcessor(*this);
        // Using std::transform to apply the transformation function to all elements and store in a new dataset
        // transform gets(begin, end, outputBegin, transformFunction) and applies the function to
        // each element, storing the result in the output range
        std::transform(
            resultProcessor.data.begin(),
            resultProcessor.data.end(),
            resultProcessor.data.begin(),
            transformFunction
        );
        return resultProcessor;
    }

    // Computes prefix sums of dataset
    DataProcessor partialSums() const;

    // =========================
    // Filtering / generation
    // =========================

    // Returns filtered dataset matching condition
    template<typename Predicate>
    DataProcessor filter(Predicate condition) const {
        DataProcessor resultProcessor;
        // Using std::copy_if to copy elements that satisfy the condition into a new dataset
        // copy_if gets(begin, end, outputBegin, condition) and copies elements that satisfy
        // the condition to the output range
        std::copy_if(
            data.begin(),
            data.end(),
            std::back_inserter(resultProcessor.data),
            condition
        );
        return resultProcessor;
    }

    // Replaces elements matching condition with new value
    template<typename Predicate>
    void replaceIf(Predicate condition, double replacementValue) {
        // Using std::replace_if to replace elements that satisfy the condition with a new value
        // replace_if gets(begin, end, condition, replacementValue) and replaces elements that satisfy
        // the condition with the replacement value
        std::replace_if(data.begin(), data.end(), condition, replacementValue);
    }

    // Fills dataset with constant value
    void fill(double fillValue) {
        // Using std::fill to fill the dataset with a constant value
        // fill gets(begin, end, fillValue) and assigns the fillValue to each element in the range
        std::fill(data.begin(), data.end(), fillValue);
    }
    // Generates values using generator function
    template<typename Generator>
    void generate(size_t elementCount, Generator generatorFunction) {
        data.resize(elementCount);
        // Using std::generate to fill the dataset with values produced by the generator function
        // generate gets(begin, end, generatorFunction) and assigns the result of the generator function
        // to each element in the range
        std::generate(data.begin(), data.end(), generatorFunction);
    }

    // =========================
    // Structure modifying
    // =========================

    // Removes elements matching condition (erase-remove idiom)
    template<typename Predicate>
    int removeIf(Predicate condition) {
        // Using std::remove_if to remove elements that satisfy the condition using the erase-remove idiom
        // remove_if gets(begin, end, condition) and moves elements that do not satisfy the
        // condition to the front of the range, returning an iterator to the new end of the range
        auto newEndIterator = std::remove_if(data.begin(), data.end(), condition);
        // Using std::distance to calculate the number of elements removed,
        // and then erasing the "removed" elements from the vector
        // distance gets(begin, end) and returns the number of elements in the range
        int removedCount = static_cast<int>(std::distance(newEndIterator, data.end()));
        // Using vector's erase method to remove the selected elements from the vector
        // erase gets(position) or erase gets(begin, end) and removes the specified elements from the vector
        data.erase(newEndIterator, data.end());
        return removedCount;
    }

    // Removes consecutive duplicates
    void unique();

    // Reverses dataset order
    void reverse();

    // Rotates dataset by given number of positions
    void rotate(size_t rotationCount);

    // Partitions dataset based on condition
    template<typename Predicate>
    int partition(Predicate condition) {
        // Using std::partition to rearrange the dataset based on the condition
        // partition gets(begin, end, condition) and rearranges the elements so that
        // elements satisfying the condition come before those that do not, returning an iterator
        // to the first element of the second group
        auto partitionPoint = std::partition(data.begin(), data.end(), condition);
        // Using std::distance to calculate the index of the partition point,
        // which is the number of elements that satisfy the condition
        // distance gets(begin, end) and returns the number of elements in the range
        return static_cast<int>(std::distance(data.begin(), partitionPoint));
    }

    // Stable partition preserving relative order
    template<typename Predicate>
    int stablePartition(Predicate condition) {
        // Using std::stable_partition to rearrange the dataset based on the condition while preserving relative order
        // stable_partition gets(begin, end, condition) and rearranges the elements so that
        // elements satisfying the condition come before those that do not, while preserving the relative order of
        // the elements, returning an iterator to the first element of the second group
        auto partitionPoint = std::stable_partition(data.begin(), data.end(), condition);
        // Using std::distance to calculate the index of the partition point,
        // which is the number of elements that satisfy the condition
        // distance gets(begin, end) and returns the number of elements in the range
        return static_cast<int>(std::distance(data.begin(), partitionPoint));
    }

    // =========================
    // Numeric algorithms
    // =========================

    // Computes dot product with another dataset
    double innerProduct(const DataProcessor& otherProcessor) const;

    // =========================
    // Output
    // =========================

    // Converts dataset to string with delimiter formatting
    std::string toString(const std::string& delimiter = ", ") const;
};

} // namespace datatools

#endif