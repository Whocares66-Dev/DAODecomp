#include "std/length_error.h"
__forceinline void throw_length(const std::string& message) {
    _ReadWriteBarrier();
    throw std::length_error(message);
}
// Throws a length error when a vector exceeds its maximum size.
// FUNCTION: 0x00898FC0
void FUN_00898FC0() { throw_length("vector<T> too long"); }
