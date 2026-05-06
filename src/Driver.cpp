#include "Driver.h"

#include "InputHelper.h"
#include "ValidationException.h"

#include <iostream>

Driver::Driver() : name("No name"), tableNumber(1), salary(0) {
}

Driver::Driver(const std::string& name, int tableNumber, double salary) {
    (*this)(name, tableNumber, salary);
}

Driver::Driver(const Driver& other) = default;
Driver::Driver(Driver&& other) noexcept = default;
Driver::~Driver() = default;

Driver& Driver::operator=(const Driver& other) = default;
Driver& Driver::operator=(Driver&& other) noexcept = default;

void Driver::operator()(const std::string& name, int tableNumber, double salary) {
    setName(name);
    setTableNumber(tableNumber);
    setSalary(salary);
}

void Driver::setName(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (text.empty()) {
        throw ValidationException("ПІБ водія не може бути порожнім.");
    }
    name = text;
}

void Driver::setTableNumber(int value) {
    if (value <= 0) {
        throw ValidationException("Табельний номер повинен бути більшим за 0.");
    }
    tableNumber = value;
}

void Driver::setSalary(double value) {
    if (value < 0) {
        throw ValidationException("Оклад не може бути від'ємним.");
    }
    salary = value;
}

std::string Driver::getName() const {
    return name;
}

int Driver::getTableNumber() const {
    return tableNumber;
}

double Driver::getSalary() const {
    return salary;
}

std::string Driver::getSurname() const {
    size_t space = name.find(' ');
    if (space == std::string::npos) {
        return name;
    }
    return name.substr(0, space);
}

std::string Driver::getInfo() const {
    return getSurname();
}

std::ostream& operator<<(std::ostream& out, const Driver& driver) {
    out << "Водій: " << driver.name << "\n"
        << "  Табельний номер: " << driver.tableNumber << "\n"
        << "  Оклад: " << driver.salary << "\n";
    return out;
}

std::istream& operator>>(std::istream& in, Driver& driver) {
    std::string name = InputHelper::readFileString(in, "ПІБ водія");
    int tableNumber = InputHelper::readFileInt(in, "табельний номер");
    double salary = InputHelper::readFileDouble(in, "оклад");

    driver(name, tableNumber, salary);
    return in;
}

