/**
 * @file TextAnalyzer.cpp
 * @brief Implementation of TextAnalyzer using STL algorithms.
 */

#include "TextAnalyzer.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <iterator>

using namespace std;

namespace datatools {

// =========================
// Constructors
// =========================

TextAnalyzer::TextAnalyzer() : textData("") {}

TextAnalyzer::TextAnalyzer(const string& inputText)
    : textData(inputText) {}

// =========================
// Helper function
// =========================

vector<string> TextAnalyzer::splitIntoWords() const {
    // Using std::istringstream to split the text into words based on whitespace
    // istringstream gets(textData) and allows us to read words using the stream extraction operator (>>)
    istringstream inputStream(textData);
    vector<string> words;
    string word;

    while (inputStream >> word) {
        words.push_back(word);
    }

    return words;
}

// =========================
// Character counting
// =========================

int TextAnalyzer::countVowels() const {
    // Using std::count_if to count the number of vowels in the text
    // count_if gets(begin, end, condition) and counts the number of elements that satisfy the condition
    // Lambda function checks if the current character is a vowel (case-insensitive)
    return count_if(textData.begin(), textData.end(), [](char currentChar) {
        char lowerChar = tolower(currentChar);
        return lowerChar == 'a' || lowerChar == 'e' ||
               lowerChar == 'i' || lowerChar == 'o' ||
               lowerChar == 'u';
    });
}

int TextAnalyzer::countConsonants() const {
    // Using std::count_if to count the number of consonants in the text
    // count_if gets(begin, end, condition) and counts the number of elements that satisfy the condition
    // Lambda function checks if the current character is an alphabetic character that is not a vowel (case-insensitive)
    return count_if(textData.begin(), textData.end(), [](char currentChar) {
        char lowerChar = tolower(currentChar);
        return isalpha(lowerChar) &&
               !(lowerChar == 'a' || lowerChar == 'e' ||
                 lowerChar == 'i' || lowerChar == 'o' ||
                 lowerChar == 'u');
    });
}

int TextAnalyzer::countDigits() const {
    // Using std::count_if to count the number of digit characters in the text
    // count_if gets(begin, end, condition) and counts the number of elements that satisfy the condition
    // Lambda function checks if the current character is a digit
    return count_if(textData.begin(), textData.end(), [](char currentChar) {
        // Using std::isdigit to check if the current character is a digit
        // isdigit gets(currentChar) and returns true if the character is a digit (0-9)
        return isdigit(currentChar);
    });
}

int TextAnalyzer::countSpaces() const {
    // Using std::count_if to count the number of whitespace characters in the text
    // count_if gets(begin, end, condition) and counts the number of elements that satisfy the condition
    // Lambda function checks if the current character is a whitespace character
    return count_if(textData.begin(), textData.end(), [](char currentChar) {
        // Using std::isspace to check if the current character is a whitespace character
        // isspace gets(currentChar) and returns true if the character is a whitespace character (space, tab, newline, etc.)
        return isspace(currentChar);
    });
}

int TextAnalyzer::countChar(char targetCharacter) const {
    // Using std::count to count the number of occurrences of a specific character in the text
    // count gets(begin, end, targetCharacter) and counts the number of elements that are equal to the target character
    return count(textData.begin(), textData.end(), targetCharacter);
}

// =========================
// Checks
// =========================

bool TextAnalyzer::isAlphaOnly() const {
    // Using std::all_of to check if all characters in the text are alphabetic characters or spaces
    // all_of gets(begin, end, condition) and returns true if all elements satisfy the condition
    // Lambda function checks if the current character is an alphabetic character or a space
    return all_of(textData.begin(), textData.end(), [](char currentChar) {
        return isalpha(currentChar) || isspace(currentChar);
    });
}

bool TextAnalyzer::hasDigits() const {
    // Using std::any_of to check if there is at least one digit character in the text
    // any_of gets(begin, end, condition) and returns true if any element satisfies the condition
    // Lambda function checks if the current character is a digit
    return any_of(textData.begin(), textData.end(), [](char currentChar) {
        return isdigit(currentChar);
    });
}

// =========================
// Transformations
// =========================

string TextAnalyzer::toUpper() const {
    string resultText = textData;
    // Using std::transform to convert all characters in the text to uppercase
    // transform gets(begin, end, outputBegin, transformFunction) and applies the transformFunction
    // to each element in the range, storing the result in the output range
    // Lambda function converts the current character to uppercase using std::toupper
    transform(resultText.begin(), resultText.end(), resultText.begin(),
              [](char currentChar) {
                // Using std::toupper to convert the current character to uppercase
                // toupper gets(currentChar) and returns the uppercase version of the character if it is
                // a lowercase letter, otherwise returns the character unchanged
                  return static_cast<char>(toupper(currentChar));
              });

    return resultText;
}

string TextAnalyzer::toLower() const {
    string resultText = textData;
    // Using std::transform to convert all characters in the text to lowercase
    // transform gets(begin, end, outputBegin, transformFunction) and applies the transformFunction
    // to each element in the range, storing the result in the output range
    // Lambda function converts the current character to lowercase using std::tolower
    transform(resultText.begin(), resultText.end(), resultText.begin(),
              [](char currentChar) {
                // Using std::tolower to convert the current character to lowercase
                // tolower gets(currentChar) and returns the lowercase version of the character if it is
                // an uppercase letter, otherwise returns the character unchanged
                  return static_cast<char>(tolower(currentChar));
              });

    return resultText;
}

string TextAnalyzer::reversed() const {
    string resultText = textData;
    // Using std::reverse to reverse the order of characters in the text
    // reverse gets(begin, end) and reverses the order of elements in-place
    reverse(resultText.begin(), resultText.end());
    return resultText;
}

string TextAnalyzer::removeDigits() const {
    string resultText = textData;
    // Using Vector's erase method combined with std::remove_if to remove all digit characters from the text
    // Using std::remove_if to remove all digit characters from the text
    // remove_if gets(begin, end, condition) and moves elements that do not satisfy the
    // condition to the front of the range, returning an iterator to the new end of the range
    // Lambda function checks if the current character is a digit using std::isdigit
    resultText.erase(
        remove_if(resultText.begin(), resultText.end(),
                  [](char currentChar) {
                      return isdigit(currentChar);
                  }),
        resultText.end()
    );

    return resultText;
}

string TextAnalyzer::removeVowels() const {
    string resultText = textData;
    // Using Vector's erase method combined with std::remove_if to remove all vowel characters from the text
    // Using std::remove_if to remove all vowel characters from the text
    // remove_if gets(begin, end, condition) and moves elements that do not satisfy the
    // condition to the front of the range, returning an iterator to the new end of the range
    // Lambda function checks if the current character is a vowel (case-insensitive)
    resultText.erase(
        remove_if(resultText.begin(), resultText.end(),
                  [](char currentChar) {
                      char lowerChar = tolower(currentChar);
                      return lowerChar == 'a' || lowerChar == 'e' ||
                             lowerChar == 'i' || lowerChar == 'o' ||
                             lowerChar == 'u';
                  }),
        resultText.end()
    );

    return resultText;
}

string TextAnalyzer::replaceChar(char targetCharacter, char replacementCharacter) const {
    string resultText = textData;
    // Using std::replace to replace all occurrences of a specific character with another character in the text
    // replace gets(begin, end, targetCharacter, replacementCharacter) and replaces all elements that
    // are equal to the targetCharacter with the replacementCharacter
    replace(resultText.begin(), resultText.end(),
            targetCharacter, replacementCharacter);

    return resultText;
}

// =========================
// Word operations
// =========================

vector<string> TextAnalyzer::getWords() const {
    // Using the helper function to split the text into words
    return splitIntoWords();
}

vector<string> TextAnalyzer::getUniqueWords() const {
    vector<string> wordsList = splitIntoWords();
    vector<string> uniqueWords;

    // Using std::sort to sort the list of words before using std::unique to get unique words
    // sort gets(begin, end) and sorts the elements in the range in ascending order
    sort(wordsList.begin(), wordsList.end());

    // Using std::unique_copy to copy unique words from the sorted list to the uniqueWords vector
    // unique_copy gets(begin, end, outputBegin) and copies unique elements from the input
    // range to the output range, returning an iterator to the end of the unique range
    unique_copy(wordsList.begin(), wordsList.end(),
                // Using std::back_inserter to insert unique words into the uniqueWords vector
                // back_inserter gets(container) and returns an output iterator that appends to the container
                back_inserter(uniqueWords));

    return uniqueWords;
}

map<string, int> TextAnalyzer::getWordFrequency() const {
    vector<string> wordsList = splitIntoWords();
    map<string, int> frequencyMap;

    for (const string& currentWord : wordsList) {
        string lowerWord = currentWord;
        // Using std::transform to convert the current word to lowercase for case-insensitive frequency counting
        // transform gets(begin, end, outputBegin, transformFunction) and applies the transformFunction
        // to each element in the range, storing the result in the output range
        // Lambda function converts the current character to lowercase using std::tolower
        transform(lowerWord.begin(), lowerWord.end(), lowerWord.begin(),
                  [](char currentChar) {
                      return static_cast<char>(tolower(currentChar));
                  });

        frequencyMap[lowerWord]++;
    }

    return frequencyMap;
}

string TextAnalyzer::longestWord() const {
    vector<string> wordsList = splitIntoWords();

    if (wordsList.empty()) {
        return "";
    }
    // Using std::max_element to find the longest word in the list of words
    // max_element gets(begin, end, compareFunction) and returns an iterator to the largest
    // element based on the comparison function
    // Lambda function compares the lengths of two words and returns true if the first word is shorter than the second word
    return *max_element(wordsList.begin(), wordsList.end(),
                        [](const string& firstWord, const string& secondWord) {
                            return firstWord.size() < secondWord.size();
                        });
}

string TextAnalyzer::shortestWord() const {
    vector<string> wordsList = splitIntoWords();

    if (wordsList.empty()) {
        return "";
    }
    // Using std::min_element to find the shortest word in the list of words
    // min_element gets(begin, end, compareFunction) and returns an iterator to the smallest
    // element based on the comparison function
    // Lambda function compares the lengths of two words and returns true if the first word is shorter than the second word
    return *min_element(wordsList.begin(), wordsList.end(),
                        [](const string& firstWord, const string& secondWord) {
                            return firstWord.size() < secondWord.size();
                        });
}

vector<string> TextAnalyzer::wordsLongerThan(size_t minLength) const {
    vector<string> wordsList = splitIntoWords();
    vector<string> resultWords;

    // Using std::copy_if to copy words that are longer than the given length to the resultWords vector
    // copy_if gets(begin, end, outputBegin, condition) and copies elements that satisfy
    // the condition from the input range to the output range, returning an iterator to the end of the copied range
    // Lambda function checks if the current word is longer than the specified minimum length
    copy_if(wordsList.begin(), wordsList.end(),
            // Using std::back_inserter to insert words that are longer than the given length into the resultWords vector
            // back_inserter gets(container) and returns an output iterator that appends to the container
            back_inserter(resultWords),
            [minLength](const string& currentWord) {
                return currentWord.size() > minLength;
            });

    return resultWords;
}

vector<string> TextAnalyzer::wordsSortedByLength() const {
    vector<string> wordsList = splitIntoWords();

    // Using std::sort with a custom comparator to sort the list of words by their length in ascending order
    // sort gets(begin, end, compareFunction) and sorts the elements in the range based on the comparison function
    // Lambda function compares the lengths of two words and returns true if the first word is shorter than the second word
    sort(wordsList.begin(), wordsList.end(),
         [](const string& firstWord, const string& secondWord) {
             return firstWord.size() < secondWord.size();
         });

    return wordsList;
}

string TextAnalyzer::joinWords(const string& delimiter) const {
    vector<string> wordsList = splitIntoWords();

    if (wordsList.empty()) {
        return "";
    }
    // Using std::ostringstream to join the list of words into a single string with the specified delimiter
    // ostringstream allows us to write formatted data to a string stream, which we can then
    // convert to a string using the str() method 
    stringstream outputStream;

    for (size_t wordIndex = 0; wordIndex < wordsList.size(); ++wordIndex) {
        outputStream << wordsList[wordIndex];

        if (wordIndex + 1 < wordsList.size()) {
            outputStream << delimiter;
        }
    }

    return outputStream.str();
}

} // namespace datatools