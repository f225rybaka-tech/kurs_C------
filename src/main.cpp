#include "Automobile.h"
#include "Driver.h"
#include "Flight.h"
#include "InputHelper.h"
#include "LightCar.h"
#include "Schedule.h"
#include "Truck.h"
#include "ValidationException.h"

#include <exception>
#include <iomanip>
#include <iostream>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

void setupConsole() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
}

void printMenu() {
    std::cout << "\n========== МЕНЮ ==========\n"
              << "1. Додати рейс\n"
              << "2. Показати всі рейси\n"
              << "3. Показати загальний об'єм і пальне\n"
              << "4. Зчитати з файлу\n"
              << "5. Записати у файл\n"
              << "6. Видалити рейс\n"
              << "7. Очистити розклад\n"
              << "0. Вихід\n";
}

template <typename T, typename Reader>
T readField(const std::string& fieldName, const std::string& example, Reader reader) {
    while (true) {
        try {
            std::cout << fieldName << " (приклад: " << example << "): ";
            return reader();
        } catch (const std::exception& error) {
            std::cout << "Помилка: " << error.what() << "\n";
            std::cout << "Повторіть введення поля \"" << fieldName << "\".\n\n";
        }
    }
}

std::string readCarNumber() {
    return readField<std::string>("Державний номер авто", "AA1234BB", []() {
        std::string value = InputHelper::readString("");
        Automobile testCar;
        testCar.setNumber(value);
        return value;
    });
}

std::string readCarBrand() {
    return readField<std::string>("Марка автомобіля", "Volvo FH", []() {
        std::string value = InputHelper::readString("");
        Automobile testCar;
        testCar.setBrand(value);
        return value;
    });
}

double readCarCapacity() {
    return readField<double>("Вантажопідйомність, т", "20", []() {
        double value = InputHelper::readDouble("", 0, false);
        Automobile testCar;
        testCar.setCapacity(value);
        return value;
    });
}

double readFuelRate() {
    return readField<double>("Норма пального, л/100 км", "28.5", []() {
        double value = InputHelper::readDouble("", 0, false);
        Automobile testCar;
        testCar.setFuelRate(value);
        return value;
    });
}

std::string readBasePlace() {
    return readField<std::string>("Місце приписки", "Kyiv ATP", []() {
        std::string value = InputHelper::readString("");
        Automobile testCar;
        testCar.setBasePlace(value);
        return value;
    });
}

std::string readBodyType() {
    return readField<std::string>("Тип кузова", "Тент", []() {
        std::string value = InputHelper::readString("");
        Truck testTruck;
        testTruck.setBodyType(value);
        return value;
    });
}

std::string readSmallCargoType() {
    return readField<std::string>("Що перевозить легковий автомобіль", "Документи", []() {
        std::string value = InputHelper::readString("");
        LightCar testCar;
        testCar.setCargoType(value);
        return value;
    });
}

int readCarType() {
    return readField<int>("Тип авто", "1", []() {
        int value = InputHelper::readInt("", 1);
        if (value != 1 && value != 2) {
            throw ValidationException("Тип авто може бути тільки 1 або 2.");
        }
        return value;
    });
}

std::string readDriverName() {
    return readField<std::string>("Прізвище та ініціали водія", "Ivanenko I.I.", []() {
        std::string value = InputHelper::readString("");
        Driver testDriver;
        testDriver.setName(value);
        return value;
    });
}

int readTableNumber() {
    return readField<int>("Табельний номер водія", "1001", []() {
        int value = InputHelper::readInt("", 1);
        Driver testDriver;
        testDriver.setTableNumber(value);
        return value;
    });
}

double readSalary() {
    return readField<double>("Оклад водія", "32000", []() {
        double value = InputHelper::readDouble("", 0, true);
        Driver testDriver;
        testDriver.setSalary(value);
        return value;
    });
}

std::string readFlightDate() {
    return readField<std::string>("Дата рейсу", "2026-05-03", []() {
        std::string value = InputHelper::readString("");
        Flight testFlight;
        testFlight.setDate(value);
        return value;
    });
}

std::string readDestination() {
    return readField<std::string>("Кінцевий пункт", "Lviv", []() {
        std::string value = InputHelper::readString("");
        Flight testFlight;
        testFlight.setDestination(value);
        return value;
    });
}

double readMileage() {
    return readField<double>("Кілометраж, км", "540", []() {
        double value = InputHelper::readDouble("", 0, false);
        Flight testFlight;
        testFlight.setMileage(value);
        return value;
    });
}

double readTons(const Automobile& automobile) {
    return readField<double>("Перевезено тонн", "18", [&automobile]() {
        double value = InputHelper::readDouble("", 0, true);
        if (value > automobile.getCapacity()) {
            throw ValidationException("Вантаж не може перевищувати вантажопідйомність авто.");
        }
        return value;
    });
}

double calculateFuelUsed(const Automobile& automobile, double mileage) {
    return automobile.getFuelRate() * mileage / 100.0;
}

void showCalculatedFuel(double fuel) {
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Розраховані витрати пального за рейс: " << fuel << " л\n";
    std::cout << "Формула: норма пального * кілометраж / 100\n";

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

int readMenuChoice() {
    return readField<int>("Ваш вибір", "1", []() {
        int value = InputHelper::readInt("", 0);
        if (value < 0 || value > 7) {
            throw ValidationException("У меню є тільки пункти від 0 до 7.");
        }
        return value;
    });
}

Automobile readAutomobileFromConsole() {
    std::cout << "\n--- Автомобіль ---\n";
    std::cout << "Тип авто: 1 - вантажний, 2 - легковий.\n";

    int type = readCarType();
    std::string number = readCarNumber();
    std::string brand = readCarBrand();
    double capacity = readCarCapacity();
    double fuelRate = readFuelRate();
    std::string basePlace = readBasePlace();

    if (type == 1) {
        std::string body = readBodyType();
        Truck truck(number, brand, capacity, fuelRate, basePlace, body);
        std::cout << "Створено вантажний автомобіль.\n";
        return truck;
    }

    std::string cargo = readSmallCargoType();
    LightCar car(number, brand, capacity, fuelRate, basePlace, cargo);
    std::cout << "Створено легковий автомобіль.\n";
    return car;
}

Driver readDriverFromConsole() {
    std::cout << "\n--- Водій ---\n";

    std::string name = readDriverName();
    int tableNumber = readTableNumber();
    double salary = readSalary();

    return Driver(name, tableNumber, salary);
}

Flight readFlightFromConsole() {
    Automobile automobile = readAutomobileFromConsole();
    Driver driver = readDriverFromConsole();

    std::cout << "\n--- Рейс ---\n";

    std::string date = readFlightDate();
    std::string destination = readDestination();
    double mileage = readMileage();
    double tons = readTons(automobile);
    double fuel = calculateFuelUsed(automobile, mileage);
    showCalculatedFuel(fuel);

    return Flight(automobile, driver, date, destination, mileage, tons, fuel);
}

void showTotals(const Schedule& schedule) {
    std::cout << "Загальний об'єм перевезень: " << schedule.getTotalTons() << " т\n";
    std::cout << "Загальні витрати пального: " << schedule.getTotalFuel() << " л\n";
}

std::string readFileName(const std::string& message) {
    std::cout << message << " (приклад: data/flights.txt, Enter = data/flights.txt): ";

    std::string fileName;
    std::getline(std::cin, fileName);
    fileName = InputHelper::trim(fileName);

    if (fileName.empty()) {
        return "data/flights.txt";
    }
    return fileName;
}

int readFlightNumberForDelete(const Schedule& schedule) {
    return readField<int>("Номер рейсу для видалення", "1", [&schedule]() {
        int number = InputHelper::readInt("", 1);
        if (static_cast<size_t>(number) > schedule.getSize()) {
            throw ValidationException("Рейсу з таким номером немає.");
        }
        return number;
    });
}

int main() {
    setupConsole();

    Schedule schedule;
    bool work = true;

    while (work) {
        try {
            printMenu();
            int choice = readMenuChoice();

            switch (choice) {
            case 1:
                schedule.addFlight(readFlightFromConsole());
                std::cout << "Рейс додано.\n";
                break;
            case 2:
                schedule.printAll();
                break;
            case 3:
                showTotals(schedule);
                break;
            case 4:
                schedule.loadFromFile(readFileName("Файл для читання"));
                std::cout << "Дані зчитано. Кількість рейсів: " << schedule.getSize() << "\n";
                break;
            case 5:
                schedule.saveToFile(readFileName("Файл для запису"));
                std::cout << "Дані записано у файл.\n";
                break;
            case 6: {
                int number = readFlightNumberForDelete(schedule);
                schedule.deleteFlight(static_cast<size_t>(number - 1));
                std::cout << "Рейс видалено.\n";
                break;
            }
            case 7:
                schedule.clear();
                std::cout << "Розклад очищено.\n";
                break;
            case 0:
                work = false;
                break;
            default:
                throw ValidationException("Немає такого пункту меню.");
            }
        } catch (const std::exception& error) {
            std::cout << "Помилка: " << error.what() << "\n";
        }
    }

    return 0;
}
