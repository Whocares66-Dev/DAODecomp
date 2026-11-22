// Keep the library's wstring typedef separate from the verified ABI declaration.
#define wstring library_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C5FA0 std::vector<SmartData::TokenPath>::size
template std::vector<SmartData::TokenPath>::size_type std::vector<SmartData::TokenPath>::size() const;
