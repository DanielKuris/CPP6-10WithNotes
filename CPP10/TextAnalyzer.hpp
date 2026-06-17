/**
 * @file TextAnalyzer.hpp
 * @brief Text processing and analysis utilities using STL algorithms.
 */

#ifndef TEXTANALYZER_HPP
#define TEXTANALYZER_HPP

#include <string>
#include <vector>
#include <map>

namespace datatools {

class TextAnalyzer {
private:
    std::string textData;

    // Splits text into words using whitespace separation
    std::vector<std::string> splitIntoWords() const;

public:
    // =========================
    // Constructors 
    // =========================

    TextAnalyzer();
    TextAnalyzer(const std::string& inputText);

    // =========================
    // Character counting
    // =========================

    // Counts vowels in text (a, e, i, o, u)
    int countVowels() const;

    // Counts consonants in text
    int countConsonants() const;

    // Counts digit characters
    int countDigits() const;

    // Counts whitespace characters
    int countSpaces() const;

    // Counts occurrences of a specific character
    int countChar(char targetCharacter) const;

    // =========================
    // Checks
    // =========================

    // Returns true if text contains only alphabetic characters and spaces
    bool isAlphaOnly() const;

    // Returns true if text contains at least one digit
    bool hasDigits() const;

    // =========================
    // Transformations
    // =========================

    // Converts all characters to uppercase
    std::string toUpper() const;

    // Converts all characters to lowercase
    std::string toLower() const;

    // Returns reversed text string
    std::string reversed() const;

    // Removes all digits from text
    std::string removeDigits() const;

    // Removes all vowels from text
    std::string removeVowels() const;

    // Replaces all occurrences of a character with another character
    std::string replaceChar(char targetCharacter, char replacementCharacter) const;

    // =========================
    // Word operations
    // =========================

    // Splits text into words
    std::vector<std::string> getWords() const;

    // Returns unique words (no duplicates)
    std::vector<std::string> getUniqueWords() const;

    // Returns frequency map of all words
    std::map<std::string, int> getWordFrequency() const;

    // Returns longest word in text
    std::string longestWord() const;

    // Returns shortest word in text
    std::string shortestWord() const;

    // Returns words longer than given length
    std::vector<std::string> wordsLongerThan(size_t minLength) const;

    // Sorts words by length (ascending)
    std::vector<std::string> wordsSortedByLength() const;

    // Joins words using delimiter
    std::string joinWords(const std::string& delimiter) const;
};

} // namespace datatools

#endif