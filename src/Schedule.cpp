#include "Schedule.h"

#include "InputHelper.h"
#include "ScheduleIterator.h"
#include "ValidationException.h"

#include <fstream>
#include <iostream>

Schedule::Schedule() = default;
Schedule::Schedule(const Schedule& other) = default;
Schedule::Schedule(Schedule&& other) noexcept = default;
Schedule::~Schedule() = default;

Schedule& Schedule::operator=(const Schedule& other) = default;
Schedule& Schedule::operator=(Schedule&& other) noexcept = default;

void Schedule::addFlight(const Flight& flight) {
    flights.push_back(flight);
}

void Schedule::deleteFlight(size_t index) {
    if (index >= flights.size()) {
        throw ValidationException("Немає рейсу з таким номером.");
    }
    flights.erase(flights.begin() + static_cast<long long>(index));
}

void Schedule::clear() {
    flights.clear();
}

size_t Schedule::getSize() const {
    return flights.size();
}

bool Schedule::isEmpty() const {
    return flights.empty();
}

const Flight& Schedule::getFlight(size_t index) const {
    if (index >= flights.size()) {
        throw ValidationException("Індекс рейсу виходить за межі масиву.");
    }
    return flights[index];
}

double Schedule::getTotalTons() const {
    double sum = 0;
    for (const Flight& flight : flights) {
        sum += flight.getTons();
    }
    return sum;
}

double Schedule::getTotalFuel() const {
    double sum = 0;
    for (const Flight& flight : flights) {
        sum += flight.getFuelUsed();
    }
    return sum;
}

ScheduleIterator Schedule::getIterator() const {
    return ScheduleIterator(*this);
}

void Schedule::saveToFile(const std::string& fileName) const {
    std::ofstream file(fileName);
    if (!file.is_open()) {
        throw ValidationException("Не вдалося відкрити файл для запису.");
    }

    file << flights.size() << "\n";
    for (const Flight& flight : flights) {
        flight.writeToFile(file);
    }
}

void Schedule::loadFromFile(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) {
        throw ValidationException("Не вдалося відкрити файл для читання.");
    }

    int count = InputHelper::readFileInt(file, "кількість рейсів");
    if (count < 0) {
        throw ValidationException("Кількість рейсів у файлі не може бути від'ємною.");
    }

    std::vector<Flight> loadedFlights;
    for (int i = 0; i < count; ++i) {
        Flight flight;
        file >> flight;
        loadedFlights.push_back(flight);
    }

    flights = loadedFlights;
}

void Schedule::printAll() const {
    if (flights.empty()) {
        std::cout << "Розклад порожній.\n";
        return;
    }

    ScheduleIterator iterator = getIterator();
    int number = 1;

    while (iterator.hasNext()) {
        std::cout << "\n======= Рейс #" << number << " =======\n";
        std::cout << iterator.next();
        ++number;
    }
}

