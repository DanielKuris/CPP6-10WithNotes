#include "CourseManager.hpp"
#include <algorithm>
#include <stdexcept>

using namespace std;

namespace registration {

// ========== Student management ==========

void CourseManager::addStudent(const StudentRecord& student)
{
    int id = getId(student);
    // Using built in "find" method to check if student already exists
    // Find gets (key, value) pair and returns an iterator to the pair if found,
    // otherwise it returns an iterator to the end of the map
    if (students.find(id) != students.end())
        throw invalid_argument("Student already exists");

    students[id] = student;
}

StudentRecord CourseManager::getStudent(int id) const
{
    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    auto it = students.find(id);

    if (it == students.end())
        throw invalid_argument("Student not found");

    // it->second is the value (StudentRecord) corresponding to the key (id) of map students
    return it->second;
}

void CourseManager::removeStudent(int id, const string& course)
{
    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    auto it = courses.find(course);

    // it->second is the value (StudentRecord) corresponding to the key (id) of map students
    if (it == courses.end() || it->second.count(id) == 0)
        throw invalid_argument("Student not enrolled");

    // Using built in "erase" method to remove student from course
    // Erase gets a key and removes the corresponding (key, value) pair from the map
    it->second.erase(id);

    grades.erase({id, course});
}

int CourseManager::getTotalStudents() const
{
    return static_cast<int>(students.size());
}

vector<int> CourseManager::getAllStudentIds() const
{
    vector<int> result;

    // Using range-based for loop to iterate through all (key, value) pairs in map students
    // Iterates over pairs of (id, StudentRecord) and we only care about id 
    // Short to: for (const auto& pair : students) { int id = pair.first; result.push_back(id); }
    // using reference auto& to avoid unnecessary copying of pairs and const to prevent modification of pairs
    for (const auto& [id, _] : students)
        result.push_back(id);

    return result;
}

// ========== Course management ==========

void CourseManager::createCourse(const string& courseName)
{
    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    if (courses.find(courseName) != courses.end())
        throw invalid_argument("Course already exists");

    // Courses is a map from courseName to set of student IDs, so we initialize the value to an empty set of student IDs
    // Set avoids duplication
    courses[courseName] = set<int>{};
}

vector<string> CourseManager::getAllCourses() const
{
    vector<string> result;

    // Using range-based for loop to iterate through all (key, value) pairs in map courses
    // Iterates over pairs of (courseName, set of student IDs) and we only care about courseName 
    // Short to: for (const auto& pair : courses) { string courseName = pair.first; result.push_back(courseName); }
    // using reference auto& to avoid unnecessary copying of pairs and const to prevent modification of pairs
    for (const auto& [name, _] : courses)
        result.push_back(name);

    return result;
}

// ========== Enrollment ==========

void CourseManager::enrollStudent(int studentId, const string& courseName)
{
    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    if (students.find(studentId) == students.end())
        throw invalid_argument("Student does not exist");

    auto it = courses.find(courseName);

    if (it == courses.end())
        throw invalid_argument("Course does not exist");

    if (it->second.count(studentId))
        throw invalid_argument("Already enrolled");

    // it->second is the value (set of student IDs) corresponding to the key (courseName) of map courses
    // Using built in "insert" method to add studentId to set of student IDs for course courseName
    // Instert gets (value) and adds it to the set, if value already exists in the set it does nothing
    it->second.insert(studentId);
}

bool CourseManager::isEnrolled(int studentId, const string& courseName) const
{   
    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    auto it = courses.find(courseName);

    if (it == courses.end())
        return false;

    // it->second is the value (set of student IDs) corresponding to the key (courseName) of map courses
    // Using built in "count" method to check if studentId is in the set 
    // Count gets (value) and returns the number of times value appears in the set. 
    // Since it's a set, it can only be 0 or 1
    return it->second.count(studentId) > 0;
}

int CourseManager::getEnrollmentCount(const string& courseName) const
{
    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    auto it = courses.find(courseName);

    if (it == courses.end())
        return 0;

    // it->second is the value (set of student IDs) corresponding to the key (courseName) of map courses
    return static_cast<int>(it->second.size());
}

vector<int> CourseManager::getEnrolledStudents(const string& courseName) const
{
    vector<int> result;

    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    auto it = courses.find(courseName);

    if (it == courses.end())
        return result;

    // it->second is the value (set of student IDs) corresponding to the key (courseName) of map courses
    for (int id : it->second)
        result.push_back(id);

    return result;
}

vector<string> CourseManager::getStudentCourses(int studentId) const
{
    vector<string> result;

    // Using range-based for loop to iterate through all (key, value) pairs in map courses
    // Iterates over pairs of (courseName, set of student IDs)
    // Since StudentID is a set, count returns only 0 or 1
    for (const auto& [course, studentsSet] : courses)
    {
        if (studentsSet.count(studentId))
            result.push_back(course);
    }

    return result;
}

// ========== Set operations ==========

vector<int> CourseManager::studentsInBothCourses(const string& course1,
                                                 const string& course2) const
{
    vector<int> result;

    auto it1 = courses.find(course1);
    auto it2 = courses.find(course2);

    if (it1 == courses.end() || it2 == courses.end())
        return result;

    for (int id : it1->second)
    {
        if (it2->second.count(id))
            result.push_back(id);
    }

    return result;
}

vector<int> CourseManager::studentsInEitherCourse(const string& course1,
                                                  const string& course2) const
{
    set<int> unionSet;

    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    auto it1 = courses.find(course1);
    auto it2 = courses.find(course2);

    // For each course, adds all student IDs to unionSet 

    if (it1 != courses.end())
        // it->second is the value (set of student IDs) corresponding to the key (courseName) of map courses
        // Using built in "insert" method to add all student IDs from course1 to unionSet
        // Inster gets (start iterator, end iterator) and adds all values in the range to the set,
        // if a value already exists in the set it does nothing
        unionSet.insert(it1->second.begin(), it1->second.end());

    if (it2 != courses.end())
        unionSet.insert(it2->second.begin(), it2->second.end());

    // Returns a vector of all students in either course 
    return vector<int>(unionSet.begin(), unionSet.end());
}

// ========== Grades ==========

void CourseManager::assignGrade(int studentId,
                               const string& courseName,
                               double grade)
{
    if (grade < 0.0 || grade > 100.0)
        throw invalid_argument("Invalid grade range");

    if (!isEnrolled(studentId, courseName))
        throw invalid_argument("Student not enrolled");

    grades[{studentId, courseName}] = grade;
}

double CourseManager::getCourseAverage(const string& courseName) const
{
    // Find gets (key, value) pair and returns an iterator to the pair if found
    // otherwise it returns an iterator to the end of the map
    auto it = courses.find(courseName);

    // it->second is the value (set of student IDs) corresponding to the key (courseName) of map courses
    if (it == courses.end() || it->second.empty())
        throw invalid_argument("No students in course");

    double sum = 0.0;
    int count = 0;

    for (int id : it->second)
    {
        auto gIt = grades.find({id, courseName});

        if (gIt != grades.end())
        {
            sum += gIt->second;
            count++;
        }
    }

    if (count == 0)
        throw invalid_argument("No grades assigned");

    return sum / count;
}

} // namespace registration