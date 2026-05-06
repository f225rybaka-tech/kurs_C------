cmake_minimum_required(VERSION 3.16)
project(JuniorTransportSchedule LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(junior_transport
    src/main.cpp
    src/ValidationException.cpp
    src/InputHelper.cpp
    src/Automobile.cpp
    src/Driver.cpp
    src/Truck.cpp
    src/LightCar.cpp
    src/TruckDriver.cpp
    src/LightCarDriver.cpp
    src/Flight.cpp
    src/Schedule.cpp
    src/ScheduleIterator.cpp
)

target_include_directories(junior_transport PRIVATE include)

