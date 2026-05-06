#include "LightCar.h"

#include "InputHelper.h"
#include "ValidationException.h"

#include <iostream>

LightCar::LightCar() : Automobile(), cargoType("Документи") {
}

LightCar::LightCar(const std::string& number,
                   const std::string& brand,
                   double capacity,
                   double fuelRate,
                   const std::string& basePlace,
                   const std::string& cargoType)
    : Automobile(number, brand, capacity, fuelRate, basePlace) {
    setCargoType(cargoType);
}

LightCar::LightCar(const LightCar& other) = default;
LightCar::LightCar(LightCar&& other) noexcept = default;
LightCar::~LightCar() = default;

LightCar& LightCar::operator=(const LightCar& other) = default;
LightCar& LightCar::operator=(LightCar&& other) noexcept = default;

void LightCar::setCargoType(const std::string& value) {
    std::string text = InputHelper::trim(value);
    if (text.empty()) {
        throw ValidationException("Тип малого вантажу не може бути порожнім.");
    }
    cargoType = text;
}

std::string LightCar::getCargoType() const {
    return cargoType;
}

std::string LightCar::getInfo() const {
    return "Легковий: " + getBrand();
}

std::ostream& operator<<(std::ostream& out, const LightCar& car) {
    out << static_cast<const Automobile&>(car);
    out << "  Тип авто: легковий\n"
        << "  Перевозить: " << car.cargoType << "\n";
    return out;
}

