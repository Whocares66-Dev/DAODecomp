// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C7860 std::vector<SmartData::TokenPath>::~vector
template std::vector<SmartData::TokenPath>::~vector();
