#pragma once

#include <cstddef>

class Flight;
class Schedule;

class ScheduleIterator {
private:
    const Schedule& schedule;
    size_t index;

public:
    explicit ScheduleIterator(const Schedule& schedule);

    bool hasNext() const;
    const Flight& next();
};

