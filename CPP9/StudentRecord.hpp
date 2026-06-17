#ifndef STUDENT_RECORD_HPP
#define STUDENT_RECORD_HPP

#include <string>
#include <tuple>
#include <vector>

namespace registration {

// ========== Define the StudentRecord type ==========
// (name, id, grade)
using StudentRecord = std::tuple<std::string, int, double>;
using Records = std::vector<StudentRecord>;

// ========== Constructors and accessors ==========
StudentRecord createRecord(const std::string& name, int id, double grade);

// ========== Accessors Inline ==========
inline std::string getName(const StudentRecord& record){
    return std::get<0>(record);
}
inline int getId(const StudentRecord& record){
    return std::get<1>(record);
}
inline double getGrade(const StudentRecord& record){
    return std::get<2>(record);
}

// ========== Utility functions ==========

// ========== Operations on individual StudentRecords ==========

// Extracts the fields of a StudentRecord into separate variables
void unpackRecord(const StudentRecord& record,
                  std::string& name,
                  int& id,
                  double& grade);

// Format a StudentRecord as a string for display
std::string formatRecord(const StudentRecord& record);

// ========== Operations on collections of StudentRecords ==========

// Calculate the average grade from a collection of StudentRecords
double averageGrade(const Records& records);

// Find the StudentRecord with the highest grade
StudentRecord bestStudent(const Records& records);

// Sort a collection of StudentRecords by grade (descending)
std::vector<StudentRecord> sortByGrade(const Records& records);

// Sort a collection of StudentRecords by name (ascending)
std::vector<StudentRecord> sortByName(const Records& records);

// Filter a collection of StudentRecords by grade (e.g., return only those with grade above a certain threshold)
std::vector<StudentRecord> filterByGrade(const Records& records,
                                         double threshold);

} // namespace registration

#endif // STUDENT_RECORD_HPP