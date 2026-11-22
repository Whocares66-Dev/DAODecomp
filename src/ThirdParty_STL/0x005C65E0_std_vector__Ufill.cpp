// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C65E0 std::vector<SmartData::TokenPath>::_Ufill
template SmartData::TokenPath* std::vector<SmartData::TokenPath>::_Ufill(SmartData::TokenPath*, unsigned, const SmartData::TokenPath&);

