#include "ScheduleIterator.h"

#include "Schedule.h"
#include "ValidationException.h"

ScheduleIterator::ScheduleIterator(const Schedule& schedule)
    : schedule(schedule), index(0) {
}

bool ScheduleIterator::hasNext() const {
    return index < schedule.getSize();
}

const Flight& ScheduleIterator::next() {
    if (!hasNext()) {
        throw ValidationException("Ітератор вийшов за межі масиву.");
    }

    const Flight& flight = schedule.getFlight(index);
    ++index;
    return flight;
}

