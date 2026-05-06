#pragma once

#include "Driver.h"
#include "LightCar.h"

class LightCarDriver : public LightCar, public Driver {
public:
    LightCarDriver();
    LightCarDriver(const LightCar& car, const Driver& driver);
    LightCarDriver(const LightCarDriver& other);
    LightCarDriver(LightCarDriver&& other) noexcept;
    ~LightCarDriver() override;

    LightCarDriver& operator=(const LightCarDriver& other);
    LightCarDriver& operator=(LightCarDriver&& other) noexcept;

    std::string getInfo() const override;
    void print() const;
};

