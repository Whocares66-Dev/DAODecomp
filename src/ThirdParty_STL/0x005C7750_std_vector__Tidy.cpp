// Keep VC8's wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C7750 std::vector<SmartData::TokenPath>::_Tidy
template void std::vector<SmartData::TokenPath>::_Tidy();
