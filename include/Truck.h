#pragma once

#include "Automobile.h"

#include <iosfwd>
#include <string>

class Truck : public Automobile {
private:
    std::string bodyType;

public:
    Truck();
    Truck(const std::string& number,
          const std::string& brand,
          double capacity,
          double fuelRate,
          const std::string& basePlace,
          const std::string& bodyType);
    Truck(const Truck& other);
    Truck(Truck&& other) noexcept;
    ~Truck() override;

    Truck& operator=(const Truck& other);
    Truck& operator=(Truck&& other) noexcept;

    void setBodyType(const std::string& value);
    std::string getBodyType() const;

    std::string getInfo() const override;

    friend std::ostream& operator<<(std::ostream& out, const Truck& truck);
};

