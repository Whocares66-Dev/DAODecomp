// Keep the CRT string typedef distinct from the layout supplied by TokenPath.h.
#define wstring crt_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C6620 std::vector<SmartData::TokenPath>::_Destroy
template void std::vector<SmartData::TokenPath>::_Destroy(SmartData::TokenPath*, SmartData::TokenPath*);
