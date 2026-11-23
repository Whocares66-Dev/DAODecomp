#include "../../include/std/out_of_range.h"

// From src/ThirdParty_STL/0x004075D0_std_out_of_range_out_of_range.cpp
// FUNCTION: 0x004075D0 std::out_of_range::out_of_range
void construct_out_of_range(void* storage, const std::string& message) { new (storage) std::out_of_range(message); }
