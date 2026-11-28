#pragma once

#include <string>

enum class Direction{

    L, 
    R, 
    H

};

struct Command{

    char32_t read;
    char32_t write;
    Direction move;

    bool operator==(const Command& another) const = default;

};