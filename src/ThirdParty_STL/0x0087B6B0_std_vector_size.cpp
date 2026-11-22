#include <vector>

// Keep the verified header's fixed-layout string separate from the STL typedef.
#define wstring VerifiedWString
#include "InputMapper/Entry.h"
#undef wstring

// FUNCTION: 0x0087B6B0 std::vector<InputMapper::Entry>::size
template std::vector<InputMapper::Entry>::size_type std::vector<InputMapper::Entry>::size() const;
