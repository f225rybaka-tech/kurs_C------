#include "TruckDriver.h"

#include <iostream>

TruckDriver::TruckDriver() : Truck(), Driver() {
}

TruckDriver::TruckDriver(const Truck& truck, const Driver& driver)
    : Truck(truck), Driver(driver) {
}

TruckDriver::TruckDriver(const TruckDriver& other) = default;
TruckDriver::TruckDriver(TruckDriver&& other) noexcept = default;
TruckDriver::~TruckDriver() = default;

TruckDriver& TruckDriver::operator=(const TruckDriver& other) = default;
TruckDriver& TruckDriver::operator=(TruckDriver&& other) noexcept = default;

std::string TruckDriver::getInfo() const {
    return getBrand() + " / " + getSurname();
}

void TruckDriver::print() const {
    std::cout << "Множинне успадкування: TruckDriver = Truck + Driver\n"
              << "  Авто: " << getBrand() << ", кузов: " << getBodyType() << "\n"
              << "  Водій: " << getName() << "\n";
}

