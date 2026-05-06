#include "Flight.h"

#include "InputHelper.h"
#include "ValidationException.h"

#include <iostream>
#include <regex>

namespace {

bool correctDateFormat(const std::string& date) {
    static const std::regex pattern(R"(\d{4}-\d{2}-\d{2})");
    return std::regex_match(date, pattern);
}

}

Flight::Flight()
    : automobile(), driver(), date("2026-01-01"), destination("Kyiv"),
      mileage(1), tons(0), fuelUsed(0) {
}

Flight::Flight(const Automobile& automobile,
               const Driver& driver,
               const std::string& date,
               const std::string& destination,
               double mileage,
               double tons,
               double fuelUsed) {
    (*this)(automobile, driver, date, destination, mileage, tons, fuelUsed);
}

Flight::Flight(const Flight& other) = default;
Flight::Flight(Flight&& other) noexcept = default;
Flight::~Flight() = default;

Flight& Flight::operator=(const Flight& other) = default;
Flight& Flight::operator=(Flight&& other) noexcept = default;

void Flight::operator()(const Automobile& automobile,
                        const Driver& driver,
                        const std::string& date,
                        const std::string& destination,
                        double mileage,
                        double tons,
                        double fuelUsed) {
    (void)fuelUsed;
    setAutomobile(automobile);
    setDriver(driver);
    setDate(date);
    setDestination(destination);
    setMileage(mileage);
    setTons(tons);
    setFuelUsed(calculateFuelUsed());
}

void Flight::setAutomobile(const Automobile& value) {
    automobile = value;
}

void Flight::setDriver(const Driver& value) {
    driver = value;
}

void Flight::setDate(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (!correctDateFormat(text)) {
        throw ValidationException("Дата повинна бути у форматі YYYY-MM-DD.");
    }
    date = text;
}

void Flight::setDestination(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (text.empty()) {
        throw ValidationException("Кінцевий пункт не може бути порожнім.");
    }
    destination = text;
}

void Flight::setMileage(double value) {
    if (value <= 0) {
        throw ValidationException("Кілометраж повинен бути більшим за 0.");
    }
    mileage = value;
}

void Flight::setTons(double value) {
    if (value < 0) {
        throw ValidationException("Кількість тонн не може бути від'ємною.");
    }
    if (value > automobile.getCapacity()) {
        throw ValidationException("Перевезено більше тонн, ніж дозволяє вантажопідйомність авто.");
    }
    tons = value;
}

void Flight::setFuelUsed(double value) {
    if (value < 0) {
        throw ValidationException("Витрати пального не можуть бути від'ємними.");
    }
    fuelUsed = value;
}

Automobile& Flight::getAutomobile() {
    return automobile;
}

Driver& Flight::getDriver() {
    return driver;
}

const Automobile& Flight::getAutomobile() const {
    return automobile;
}

const Driver& Flight::getDriver() const {
    return driver;
}

std::string Flight::getDate() const {
    return date;
}

std::string Flight::getDestination() const {
    return destination;
}

double Flight::getMileage() const {
    return mileage;
}

double Flight::getTons() const {
    return tons;
}

double Flight::getFuelUsed() const {
    return fuelUsed;
}

double Flight::calculateFuelUsed() const {
    return automobile.getFuelRate() * mileage / 100.0;
}

std::string Flight::getInfo() const {
    return destination;
}

void Flight::writeToFile(std::ostream& out) const {
    out << automobile.getNumber() << "\n"
        << automobile.getBrand() << "\n"
        << automobile.getCapacity() << "\n"
        << automobile.getFuelRate() << "\n"
        << automobile.getBasePlace() << "\n"
        << driver.getName() << "\n"
        << driver.getTableNumber() << "\n"
        << driver.getSalary() << "\n"
        << date << "\n"
        << destination << "\n"
        << mileage << "\n"
        << tons << "\n"
        << fuelUsed << "\n";
}

std::ostream& operator<<(std::ostream& out, const Flight& flight) {
    out << "Рейс\n"
        << "  Дата: " << flight.date << "\n"
        << "  Кінцевий пункт: " << flight.destination << "\n"
        << "  Кілометраж: " << flight.mileage << " км\n"
        << "  Перевезено: " << flight.tons << " т\n"
        << "  Витрачено пального: " << flight.fuelUsed << " л\n"
        << flight.automobile
        << flight.driver;
    return out;
}

std::istream& operator>>(std::istream& in, Flight& flight) {
    Automobile automobile;
    Driver driver;

    in >> automobile;
    in >> driver;

    std::string date = InputHelper::readFileString(in, "дата рейсу");
    std::string destination = InputHelper::readFileString(in, "кінцевий пункт");
    double mileage = InputHelper::readFileDouble(in, "кілометраж");
    double tons = InputHelper::readFileDouble(in, "перевезено тонн");
    double fuelUsed = InputHelper::readFileDouble(in, "витрати пального");

    flight(automobile, driver, date, destination, mileage, tons, fuelUsed);
    return in;
}
