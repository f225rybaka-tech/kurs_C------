#pragma once

#include <iosfwd>
#include <string>

namespace InputHelper {

std::string trim(const std::string& text);

std::string readString(const std::string& message);
int readInt(const std::string& message, int minValue);
double readDouble(const std::string& message, double minValue, bool canBeEqual);

std::string readFileString(std::istream& in, const std::string& fieldName);
int readFileInt(std::istream& in, const std::string& fieldName);
double readFileDouble(std::istream& in, const std::string& fieldName);

}

