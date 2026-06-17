#include "StudentRecord.hpp"
#include "StringUtils.hpp"
#include <algorithm>
#include <stdexcept>
#include <numeric>

using namespace std;

namespace registration {

// ========== Create StudentRecord ==========
StudentRecord createRecord(const string& name, int id, double grade)
{
    if (id <= 0)
        throw invalid_argument("ID must be positive");

    if (grade < 0.0 || grade > 100.0)
        throw invalid_argument("Grade must be between 0 and 100");


    // Using built in make_tuple of <tuple> to create a StudentRecord
    return make_tuple(name, id, grade);
}

// ========== Unpack Record ==========
void unpackRecord(const StudentRecord& record,
                  string& name,
                  int& id,
                  double& grade)
{   
    // Tie creates a temporary tuple reference
    tie(name, id, grade) = record;
}

// ========== Format Record ==========
string formatRecord(const StudentRecord& record)
{
    return get<0>(record) + " (ID: " +
           to_string(get<1>(record)) +
           ", Grade: " +
           (trimZero(to_string(get<2>(record)))) + ")";
}

// ========== Average Grade ==========
double averageGrade(const vector<StudentRecord>& records)
{
    if (records.empty())
        throw invalid_argument("Cannot compute average of empty list");

    double sum = 0.0;

    for (const auto& r : records)
        sum += get<2>(r);

    return sum / records.size();
}

// ========== Best Student ==========
StudentRecord bestStudent(const vector<StudentRecord>& records)
{
    if (records.empty())
        throw invalid_argument("Empty student list");

    // Use max_element with a custom comparator (lambda) to find the record with the highest grade
    // Max elements returns an iterator, so we dereference it to get the StudentRecord
    // The capture list [] is empty because there's no need to capture or update any external variables
    return *max_element(records.begin(), records.end(),
        [](const StudentRecord& a, const StudentRecord& b)
        {
            return get<2>(a) < get<2>(b);
        });
}

// ========== Sort by Grade (Descending) ==========
vector<StudentRecord> sortByGrade(const vector<StudentRecord>& records)
{
    vector<StudentRecord> result = records;

    // Use sort with a custom comparator (lambda) to sort by grade in descending order
    // The capture list [] is empty because there's no need to capture or update any external variables
    sort(result.begin(), result.end(),
        [](const StudentRecord& a, const StudentRecord& b)
        {
            return get<2>(a) > get<2>(b);
        });

    return result;
}

// ========== Sort by Name (Ascending) ==========
vector<StudentRecord> sortByName(const vector<StudentRecord>& records)
{
    vector<StudentRecord> result = records;

    // Use sort with a custom comparator (lambda) to sort by name in ascending order
    // The capture list [] is empty because there's no need to capture or update any external variables
    sort(result.begin(), result.end(),
        [](const StudentRecord& a, const StudentRecord& b)
        {
            return get<0>(a) < get<0>(b);
        });

    return result;
}

// ========== Filter by Grade ==========
vector<StudentRecord> filterByGrade(const vector<StudentRecord>& records,
                                   double threshold)
{
    vector<StudentRecord> result;

    for (const auto& r : records)
    {
        if (get<2>(r) > threshold)
            // Push_back adds the record to the end of the result vector
            result.push_back(r);
    }

    return result;
}

} // namespace registration