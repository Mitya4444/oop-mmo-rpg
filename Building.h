#pragma once

#include <cstddef>
#include <string>
#include "Resources.h"

struct Building {
    std::size_t id;
    std::string type;
    int x;
    int y;
    Resources allocated;
};
