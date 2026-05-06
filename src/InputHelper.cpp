#include "InputHelper.h"

#include "ValidationException.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

namespace {

int parseInt(const std::string& text, const std::string& fieldName) {
    try {
        size_t used = 0;
        int value = std::stoi(text, &used);
        if (used != text.size()) {
            throw ValidationException("Поле \"" + fieldName + "\" повинно бути цілим числом.");
        }
        return value;
    } catch (const std::invalid_argument&) {
        throw ValidationException("Поле \"" + fieldName + "\" повинно бути цілим числом.");
    } catch (const std::out_of_range&) {
        throw ValidationException("Поле \"" + fieldName + "\" має занадто велике число.");
    }
}

double parseDouble(std::string text, const std::string& fieldName) {
    std::replace(text.begin(), text.end(), ',', '.');

    try {
        size_t used = 0;
        double value = std::stod(text, &used);
        if (used != text.size()) {
            throw ValidationException("Поле \"" + fieldName + "\" повинно бути числом.");
        }
        return value;
    } catch (const std::invalid_argument&) {
        throw ValidationException("Поле \"" + fieldName + "\" повинно бути числом.");
    } catch (const std::out_of_range&) {
        throw ValidationException("Поле \"" + fieldName + "\" має занадто велике число.");
    }
}

}

namespace InputHelper {

std::string trim(const std::string& text) {
    size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }

    size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }

    return text.substr(begin, end - begin);
}

std::string readString(const std::string& message) {
    std::cout << message;

    std::string value;
    std::getline(std::cin, value);
    value = trim(value);

    if (value.empty()) {
        throw ValidationException("Рядок не може бути порожнім.");
    }

    return value;
}

int readInt(const std::string& message, int minValue) {
    std::string value = readString(message);
    int number = parseInt(value, message);

    if (number < minValue) {
        throw ValidationException("Число повинно бути не менше " + std::to_string(minValue) + ".");
    }

    return number;
}

double readDouble(const std::string& message, double minValue, bool canBeEqual) {
    std::string value = readString(message);
    double number = parseDouble(value, message);

    if (canBeEqual) {
        if (number < minValue) {
            throw ValidationException("Число повинно бути не менше заданого мінімуму.");
        }
    } else {
        if (number <= minValue) {
            throw ValidationException("Число повинно бути більшим за заданий мінімум.");
        }
    }

    return number;
}

std::string readFileString(std::istream& in, const std::string& fieldName) {
    std::string value;
    if (!std::getline(in, value)) {
        throw ValidationException("Не вдалося прочитати поле з файлу: " + fieldName);
    }

    value = trim(value);
    if (value.empty()) {
        throw ValidationException("Порожнє поле у файлі: " + fieldName);
    }

    return value;
}

int readFileInt(std::istream& in, const std::string& fieldName) {
    return parseInt(readFileString(in, fieldName), fieldName);
}

double readFileDouble(std::istream& in, const std::string& fieldName) {
    return parseDouble(readFileString(in, fieldName), fieldName);
}

}

