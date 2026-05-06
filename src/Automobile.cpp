#include "Automobile.h"

#include "InputHelper.h"
#include "ValidationException.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <regex>

Automobile::Automobile()
    : number("AA0000AA"), brand("Unknown"), capacity(1.0), fuelRate(1.0), basePlace("Unknown") {
}

Automobile::Automobile(const std::string& number,
                       const std::string& brand,
                       double capacity,
                       double fuelRate,
                       const std::string& basePlace) {
    (*this)(number, brand, capacity, fuelRate, basePlace);
}

Automobile::Automobile(const Automobile& other) = default;
Automobile::Automobile(Automobile&& other) noexcept = default;
Automobile::~Automobile() = default;

Automobile& Automobile::operator=(const Automobile& other) = default;
Automobile& Automobile::operator=(Automobile&& other) noexcept = default;

void Automobile::operator()(const std::string& number,
                            const std::string& brand,
                            double capacity,
                            double fuelRate,
                            const std::string& basePlace) {
    setNumber(number);
    setBrand(brand);
    setCapacity(capacity);
    setFuelRate(fuelRate);
    setBasePlace(basePlace);
}

void Automobile::setNumber(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (text.empty()) {
        throw ValidationException("Державний номер автомобіля не може бути порожнім.");
    }

    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });

    const std::regex carNumberRegex("^[A-Z]{2}[0-9]{4}[A-Z]{2}$");
    if (!std::regex_match(text, carNumberRegex)) {
        throw ValidationException("Номер авто повинен мати формат AA1234BB: 2 латинські літери, 4 цифри, 2 латинські літери.");
    }

    number = text;
}

void Automobile::setBrand(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (text.empty()) {
        throw ValidationException("Марка автомобіля не може бути порожньою.");
    }
    brand = text;
}

void Automobile::setCapacity(double value) {
    if (value <= 0) {
        throw ValidationException("Вантажопідйомність повинна бути більшою за 0.");
    }
    capacity = value;
}

void Automobile::setFuelRate(double value) {
    if (value <= 0) {
        throw ValidationException("Норма витрат пального повинна бути більшою за 0.");
    }
    fuelRate = value;
}

void Automobile::setBasePlace(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (text.empty()) {
        throw ValidationException("Місце приписки не може бути порожнім.");
    }
    basePlace = text;
}

std::string Automobile::getNumber() const {
    return number;
}

std::string Automobile::getBrand() const {
    return brand;
}

double Automobile::getCapacity() const {
    return capacity;
}

double Automobile::getFuelRate() const {
    return fuelRate;
}

std::string Automobile::getBasePlace() const {
    return basePlace;
}

std::string Automobile::getInfo() const {
    return brand;
}

std::ostream& operator<<(std::ostream& out, const Automobile& car) {
    out << "Автомобіль: " << car.brand << "\n"
        << "  Держ. номер: " << car.number << "\n"
        << "  Вантажопідйомність: " << car.capacity << " т\n"
        << "  Норма пального: " << car.fuelRate << " л/100 км\n"
        << "  Місце приписки: " << car.basePlace << "\n";
    return out;
}

std::istream& operator>>(std::istream& in, Automobile& car) {
    std::string number = InputHelper::readFileString(in, "державний номер");
    std::string brand = InputHelper::readFileString(in, "марка");
    double capacity = InputHelper::readFileDouble(in, "вантажопідйомність");
    double fuelRate = InputHelper::readFileDouble(in, "норма пального");
    std::string basePlace = InputHelper::readFileString(in, "місце приписки");

    car(number, brand, capacity, fuelRate, basePlace);
    return in;
}
