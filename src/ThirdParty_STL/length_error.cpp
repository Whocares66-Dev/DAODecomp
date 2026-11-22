// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "../../include/std/length_error.h"
#pragma inline_depth(0)

// FUNCTION: 0x00401A40
std::length_error::length_error(const std::string& message) : std::logic_error(message) {
}

// FUNCTION: 0x00401B20
std::length_error::length_error(const std::length_error& other) : std::logic_error(other) {
}
