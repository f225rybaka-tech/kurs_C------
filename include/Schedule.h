#pragma once

#include "Flight.h"

#include <cstddef>
#include <string>
#include <vector>

class ScheduleIterator;

class Schedule {
private:
    std::vector<Flight> flights;

public:
    Schedule();
    Schedule(const Schedule& other);
    Schedule(Schedule&& other) noexcept;
    ~Schedule();

    Schedule& operator=(const Schedule& other);
    Schedule& operator=(Schedule&& other) noexcept;

    void addFlight(const Flight& flight);
    void deleteFlight(size_t index);
    void clear();

    size_t getSize() const;
    bool isEmpty() const;
    const Flight& getFlight(size_t index) const;

    double getTotalTons() const;
    double getTotalFuel() const;

    ScheduleIterator getIterator() const;

    void saveToFile(const std::string& fileName) const;
    void loadFromFile(const std::string& fileName);
    void printAll() const;
};

