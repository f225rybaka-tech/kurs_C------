#pragma once

#include "Displayable.h"

#include <iosfwd>
#include <string>

class Automobile : public virtual Displayable {
private:
    std::string number;
    std::string brand;
    double capacity;
    double fuelRate;
    std::string basePlace;

public:
    Automobile();
    Automobile(const std::string& number,
               const std::string& brand,
               double capacity,
               double fuelRate,
               const std::string& basePlace);
    Automobile(const Automobile& other);
    Automobile(Automobile&& other) noexcept;
    virtual ~Automobile();

    Automobile& operator=(const Automobile& other);
    Automobile& operator=(Automobile&& other) noexcept;

    void operator()(const std::string& number,
                    const std::string& brand,
                    double capacity,
                    double fuelRate,
                    const std::string& basePlace);

    void setNumber(const std::string& value);
    void setBrand(const std::string& value);
    void setCapacity(double value);
    void setFuelRate(double value);
    void setBasePlace(const std::string& value);

    std::string getNumber() const;
    std::string getBrand() const;
    double getCapacity() const;
    double getFuelRate() const;
    std::string getBasePlace() const;

    std::string getInfo() const override;

    friend std::ostream& operator<<(std::ostream& out, const Automobile& car);
    friend std::istream& operator>>(std::istream& in, Automobile& car);
};

