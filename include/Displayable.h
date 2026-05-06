#pragma once

#include <string>

class Displayable {
public:
    virtual ~Displayable() = default;
    virtual std::string getInfo() const = 0;
};

