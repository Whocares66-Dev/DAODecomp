#define wstring VC8_wstring
#include <vector>
#include <string>
#undef wstring
#include "InputMapper/Entry.h"

// Resizes a vector of input mappings.
// FUNCTION: 0x0087C2C0 std::vector<InputMapper::Entry>::resize
template void std::vector<InputMapper::Entry>::resize(size_type, InputMapper::Entry);
