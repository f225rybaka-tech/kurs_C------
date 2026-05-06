#include "LightCarDriver.h"

#include <iostream>

LightCarDriver::LightCarDriver() : LightCar(), Driver() {
}

LightCarDriver::LightCarDriver(const LightCar& car, const Driver& driver)
    : LightCar(car), Driver(driver) {
}

LightCarDriver::LightCarDriver(const LightCarDriver& other) = default;
LightCarDriver::LightCarDriver(LightCarDriver&& other) noexcept = default;
LightCarDriver::~LightCarDriver() = default;

LightCarDriver& LightCarDriver::operator=(const LightCarDriver& other) = default;
LightCarDriver& LightCarDriver::operator=(LightCarDriver&& other) noexcept = default;

std::string LightCarDriver::getInfo() const {
    return getBrand() + " / " + getSurname();
}

void LightCarDriver::print() const {
    std::cout << "Множинне успадкування: LightCarDriver = LightCar + Driver\n"
              << "  Авто: " << getBrand() << ", вантаж: " << getCargoType() << "\n"
              << "  Водій: " << getName() << "\n";
}

