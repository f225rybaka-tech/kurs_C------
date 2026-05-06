#pragma once

#include "Automobile.h"
#include "Displayable.h"
#include "Driver.h"

#include <iosfwd>
#include <string>

class Flight : public Displayable {
private:
    Automobile automobile;
    Driver driver;
    std::string date;
    std::string destination;
    double mileage;
    double tons;
    double fuelUsed;

public:
    Flight();
    Flight(const Automobile& automobile,
           const Driver& driver,
           const std::string& date,
           const std::string& destination,
           double mileage,
           double tons,
           double fuelUsed);
    Flight(const Flight& other);
    Flight(Flight&& other) noexcept;
    ~Flight() override;

    Flight& operator=(const Flight& other);
    Flight& operator=(Flight&& other) noexcept;

    void operator()(const Automobile& automobile,
                    const Driver& driver,
                    const std::string& date,
                    const std::string& destination,
                    double mileage,
                    double tons,
                    double fuelUsed);

    void setAutomobile(const Automobile& value);
    void setDriver(const Driver& value);
    void setDate(const std::string& value);
    void setDestination(const std::string& value);
    void setMileage(double value);
    void setTons(double value);
    void setFuelUsed(double value);

    Automobile& getAutomobile();
    Driver& getDriver();
    const Automobile& getAutomobile() const;
    const Driver& getDriver() const;
    std::string getDate() const;
    std::string getDestination() const;
    double getMileage() const;
    double getTons() const;
    double getFuelUsed() const;
    double calculateFuelUsed() const;

    std::string getInfo() const override;
    void writeToFile(std::ostream& out) const;

    friend std::ostream& operator<<(std::ostream& out, const Flight& flight);
    friend std::istream& operator>>(std::istream& in, Flight& flight);
};
