#pragma once

#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>

// Note: This class provides template specializations for formatting different types (int, double, bool, string).

namespace metaengine {

// ================= PRIMARY TEMPLATE =================
template<typename T>
struct Formatter;

// ================= INT =================
// The int template specialization provides methods to format integers in decimal and hexadecimal formats.
template<>
struct Formatter<int> {

    static std::string format(int value) {
        return std::to_string(value);
    }

    static std::string formatHex(int value) {
        std::stringstream ss;
        ss << "0x" << std::uppercase << std::hex << value;
        return ss.str();
    }
};

// ================= DOUBLE =================
// The double template specialization provides methods to format doubles with specified precision,
// ie; formatting a double to a fixed number of decimal places,
// in scientific notation, and with labels.
template<>
struct Formatter<double> {

    static std::string format(double value, int precision) {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(precision) << value;
        return ss.str();
    }

    static std::string formatScientific(double value, int precision) {
        std::ostringstream ss;
        ss << std::scientific << std::setprecision(precision) << value;
        return ss.str();
    }

    static std::string formatWithLabel(const std::string& label, double value) {
        std::ostringstream ss;
        ss << label << ": " << value;
        return ss.str();
    }
};

// ================= BOOL =================
// The bool template specialization provides methods to format boolean values,
// such as "true"/"false", "Yes"/"No", and "ON"/"OFF".
template<>
struct Formatter<bool> {

    static std::string format(bool value) {
        return value ? "true" : "false";
    }

    static std::string formatYesNo(bool value) {
        return value ? "Yes" : "No";
    }

    static std::string formatOnOff(bool value) {
        return value ? "ON" : "OFF";
    }
};

// ================= STRING =================
// The string template specialization provides methods to format strings values,
// such as adding slashes, converting to uppercase/lowercase, and formatting with labels.
template<>
struct Formatter<std::string> {

    static std::string format(const std::string& value) {
        return "\"" + value + "\"";
    }

    static std::string formatUpper(std::string value) {
        std::transform(value.begin(), value.end(), value.begin(), ::toupper);
        return value;
    }

    static std::string formatLower(std::string value) {
        std::transform(value.begin(), value.end(), value.begin(), ::tolower);
        return value;
    }

    static std::string formatWithLabel(const std::string& label, const std::string& value) {
        std::ostringstream ss;
        ss << label << ": \"" << value << "\" (length: " << value.size() << ")";
        return ss.str();
    }
};

} // namespace metaengine