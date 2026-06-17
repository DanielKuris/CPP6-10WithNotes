#include "StringUtils.hpp"
#include <algorithm>
#include <cctype>

using namespace std;

namespace registration {

// ========== toUpper ==========
string toUpper(const string& str)
{
    string result = str;

    for (char& c : result)
        // Using toupper from <cctype> to convert to uppercase
        // toupper gets and returns an int, so we cast back to char
        // toupper expects a positive value, therefore:
        // Casting to unsigned char is necessary to avoid undefined behavior for negative char values
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));

    return result;
}

// ========== toLower ==========
string toLower(const string& str)
{
    string result = str;

    for (char& c : result)
        // Using tolower from <cctype> to convert to lowercase
        // tolower gets and returns an int, so we cast back to char
        // tolower expects a positive value, therefore:
        // Casting to unsigned char is necessary to avoid undefined behavior for negative char values
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

    return result;
}

// ========== trim ==========
string trim(const string& str)
{
    size_t start = 0;
    size_t end = str.size();

    // Loops from the edges of a string until it finds a non-whitespace character

    // Use isspace from <cctype> to check for whitespace characters
    while (start < end && isspace(str[start]))
        start++;

    // Use isspace from <cctype> to check for whitespace characters
    while (end > start && isspace(str[end - 1]))
        end--;

    // Use substr to extract the trimmed portion of the string
    // Substr gets (index, length)
    return str.substr(start, end - start);
}

// ========== trimZero ==========
string trimZero(const string& str){
    size_t start = 0;
    size_t end = str.size();

    // Loops from the end of a string until it finds a non-zero character
    // Only if there is a dot in the string
    if (str.find('.') != string::npos) {
        while (end > start && str[end - 1] == '0')
            end--;

        // If the last character is a dot, remove it as well
        if (end > start && str[end - 1] == '.')
            end--;
    }

    // Use substr to extract the trimmed portion of the string
    // Substr gets (index, length)
    return str.substr(start, end - start);
}

// ========== split ==========
vector<string> split(const string& str, char delimiter)
{
    vector<string> result;
    string current;

    // Loops over all the characters in the input string.
    // Each iteration builds up a substring until the delimiter is found
    // The substring is pushed into the result vector
    for (char c : str)
    {
        if (c == delimiter)
        {
            result.push_back(current);
            current.clear();
        }
        else
        {
            current += c;
        }
    }

    result.push_back(current);
    return result;
}

// ========== join ==========

// Example: join({"apple", "banana", "cherry"}, ", ") returns "apple, banana, cherry"
// ie; adding the delimiter between each part                       ^       ^   
string join(const vector<string>& parts, const string& delimiter)
{
    if (parts.empty())
        return "";

    string result = parts[0];

    for (size_t i = 1; i < parts.size(); i++)
    {
        result += delimiter + parts[i];
    }

    return result;
}

// ========== startsWith ==========
bool startsWith(const string& str, const string& prefix)
{
    if (prefix.size() > str.size())
        return false;

    // Substr gets (index, length)
    return str.substr(0, prefix.size()) == prefix;
}

// ========== endsWith ==========
bool endsWith(const string& str, const string& suffix)
{
    if (suffix.size() > str.size())
        return false;

    // Substr gets (index, length)
    return str.substr(str.size() - suffix.size(), suffix.size()) == suffix;
}

// ========== replaceAll ==========
string replaceAll(const string& str,
                  const string& from,
                  const string& to)
{
    if (from.empty())
        return str;

    string result = str;
    // Pos tracks the current position in the string 
    size_t pos = 0;

    // Loops through the string and replaces all occurrences of 'from' with 'to'
    // npos is a constant representing "not found", so the loop continues until there are no more occurrences of 'from'
    // Using built in "find" to locate the next occurrence of 'from' starting from position 'pos'
    while ((pos = result.find(from, pos)) != string::npos)
    {
        // Using built in "replace" to replace the found substring with 'to'
        // Replace gets (index, length, new string)
        result.replace(pos, from.size(), to);
        pos += to.size();
    }

    return result;
}

// ========== countChar ==========
int countChar(const string& str, char character)
{
    int count = 0;

    for (char ch : str)
    {
        if (ch == character)
            count++;
    }

    return count;
}

// ========== isPalindrome ==========
// This method is case-insensitive 
// Example: "Race Car" returns true (from test.cpp)
bool isPalindrome(const string& str)
{
    string normalized;

    // Loops through the input string and builds a normalized version that is lowercase and has no whitespace
    for (char c : str)
    {
        if (!isspace(static_cast<unsigned char>(c)))
            normalized += tolower(static_cast<unsigned char>(c));
    }

    string reversed = normalized;
    // Using built in "reverse" to reverse the normalized string
    // Reverse gets (begin iterator, end iterator)
    // Reverse returns void, and modifies the given string
    reverse(reversed.begin(), reversed.end());

    return normalized == reversed;
}

// ========== reverseString ==========
string reverseString(const string& str)
{
    string result = str;
    reverse(result.begin(), result.end());
    return result;
}

} // namespace registration