#pragma once

#include "Displayable.h"

#include <iosfwd>
#include <string>

class Driver : public virtual Displayable {
private:
    std::string name;
    int tableNumber;
    double salary;

public:
    Driver();
    Driver(const std::string& name, int tableNumber, double salary);
    Driver(const Driver& other);
    Driver(Driver&& other) noexcept;
    virtual ~Driver();

    Driver& operator=(const Driver& other);
    Driver& operator=(Driver&& other) noexcept;

    void operator()(const std::string& name, int tableNumber, double salary);

    void setName(const std::string& value);
    void setTableNumber(int value);
    void setSalary(double value);

    std::string getName() const;
    int getTableNumber() const;
    double getSalary() const;
    std::string getSurname() const;

    std::string getInfo() const override;

    friend std::ostream& operator<<(std::ostream& out, const Driver& driver);
    friend std::istream& operator>>(std::istream& in, Driver& driver);
};

