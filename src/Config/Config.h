#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>


struct Config {
    int         version          = 2;
    bool        enableRandomSeed = false;
    std::int64_t seedValue       = 123456789;
};
