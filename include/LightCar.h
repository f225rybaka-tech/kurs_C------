#pragma once

#include "Automobile.h"

#include <iosfwd>
#include <string>

class LightCar : public Automobile {
private:
    std::string cargoType;

public:
    LightCar();
    LightCar(const std::string& number,
             const std::string& brand,
             double capacity,
             double fuelRate,
             const std::string& basePlace,
             const std::string& cargoType);
    LightCar(const LightCar& other);
    LightCar(LightCar&& other) noexcept;
    ~LightCar() override;

    LightCar& operator=(const LightCar& other);
    LightCar& operator=(LightCar&& other) noexcept;

    void setCargoType(const std::string& value);
    std::string getCargoType() const;

    std::string getInfo() const override;

    friend std::ostream& operator<<(std::ostream& out, const LightCar& car);
};

