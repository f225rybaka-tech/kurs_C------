#include "Truck.h"

#include "InputHelper.h"
#include "ValidationException.h"

#include <iostream>

Truck::Truck() : Automobile(), bodyType("Бортовий") {
}

Truck::Truck(const std::string& number,
             const std::string& brand,
             double capacity,
             double fuelRate,
             const std::string& basePlace,
             const std::string& bodyType)
    : Automobile(number, brand, capacity, fuelRate, basePlace) {
    setBodyType(bodyType);
}

Truck::Truck(const Truck& other) = default;
Truck::Truck(Truck&& other) noexcept = default;
Truck::~Truck() = default;

Truck& Truck::operator=(const Truck& other) = default;
Truck& Truck::operator=(Truck&& other) noexcept = default;

void Truck::setBodyType(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (text.empty()) {
        throw ValidationException("Тип кузова не може бути порожнім.");
    }
    bodyType = text;
}

std::string Truck::getBodyType() const {
    return bodyType;
}

std::string Truck::getInfo() const {
    return "Вантажний: " + getBrand();
}

std::ostream& operator<<(std::ostream& out, const Truck& truck) {
    out << static_cast<const Automobile&>(truck);
    out << "  Тип авто: вантажний\n"
        << "  Тип кузова: " << truck.bodyType << "\n";
    return out;
}

