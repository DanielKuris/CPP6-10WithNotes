#ifndef COURSE_MANAGER_HPP
#define COURSE_MANAGER_HPP

#include <string>
#include <map>
#include <set>
#include <vector>
#include "StudentRecord.hpp"

namespace registration {

// ========== CourseManager class ==========
class CourseManager
{
private:
    // studentId -> StudentRecord
    std::map<int, StudentRecord> students;

    // courseName -> set of student IDs
    std::map<std::string, std::set<int>> courses;

    // (studentId, courseName) -> grade
    std::map<std::pair<int, std::string>, double> grades;

public:
    // ========== Student management ==========
    void addStudent(const StudentRecord& student);
    StudentRecord getStudent(int id) const;
    void removeStudent(int id, const std::string& course);

    int getTotalStudents() const;
    std::vector<int> getAllStudentIds() const;

    // ========== Course management ==========
    void createCourse(const std::string& courseName);
    std::vector<std::string> getAllCourses() const;

    // ========== Enrollment ==========
    void enrollStudent(int studentId, const std::string& courseName);
    bool isEnrolled(int studentId, const std::string& courseName) const;

    int getEnrollmentCount(const std::string& courseName) const;
    std::vector<int> getEnrolledStudents(const std::string& courseName) const;

    std::vector<std::string> getStudentCourses(int studentId) const;

    // ========== Set operations ==========
    std::vector<int> studentsInBothCourses(const std::string& course1,
                                           const std::string& course2) const;

    std::vector<int> studentsInEitherCourse(const std::string& course1,
                                            const std::string& course2) const;

    // ========== Grades ==========
    void assignGrade(int studentId,
                     const std::string& courseName,
                     double grade);

    double getCourseAverage(const std::string& courseName) const;
};

} // namespace registration

#endif // COURSE_MANAGER_HPP