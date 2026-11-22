// Keep VC8's wide-string typedef separate from the verified layout declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C77A0 std::vector<SmartData::TokenPath>::erase
template std::vector<SmartData::TokenPath>::iterator std::vector<SmartData::TokenPath>::erase(iterator, iterator);
