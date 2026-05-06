#pragma once

#include "Driver.h"
#include "Truck.h"

class TruckDriver : public Truck, public Driver {
public:
    TruckDriver();
    TruckDriver(const Truck& truck, const Driver& driver);
    TruckDriver(const TruckDriver& other);
    TruckDriver(TruckDriver&& other) noexcept;
    ~TruckDriver() override;

    TruckDriver& operator=(const TruckDriver& other);
    TruckDriver& operator=(TruckDriver&& other) noexcept;

    std::string getInfo() const override;
    void print() const;
};

