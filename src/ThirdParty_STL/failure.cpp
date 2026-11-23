#include "../../include/std/ios_base/failure.h"

// From src/ThirdParty_STL/0x00407C30_std_ios_base_failure_failure.cpp
// FUNCTION: 0x00407C30 std::ios_base::failure::failure
void construct_ios_failure(void* p, const std::ios_base::failure& other) { new (p) std::ios_base::failure(other); }
