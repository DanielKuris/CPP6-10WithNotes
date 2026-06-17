#ifndef STRING_UTILS_HPP
#define STRING_UTILS_HPP

#include <string>
#include <vector>

namespace registration {

// ========== String transformation ==========
std::string toUpper(const std::string& str);
std::string toLower(const std::string& str);

// ========== Whitespace handling ==========
std::string trim(const std::string& str);

// ========== 0's handling ========== // This is an helper method that isn't required by the assignment
// Trims a numeric string by removing trailing zeros and the decimal point if not needed
std::string trimZero(const std::string& str);

// ========== Splitting and joining ==========
std::vector<std::string> split(const std::string& str, char delimiter);
std::string join(const std::vector<std::string>& parts, const std::string& delimiter);

// ========== Queries ==========
bool startsWith(const std::string& str, const std::string& prefix);
bool endsWith(const std::string& str, const std::string& suffix);

// ========== Modifications ==========
std::string replaceAll(const std::string& str,
                       const std::string& from,
                       const std::string& to);

// ========== Analysis ==========
int countChar(const std::string& str, char character);
bool isPalindrome(const std::string& str);

// ========== Utility ==========
std::string reverseString(const std::string& str);

} // namespace registration

#endif // STRING_UTILS_HPP