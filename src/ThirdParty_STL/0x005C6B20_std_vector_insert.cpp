// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"

// FUNCTION: 0x005C6B20 std::vector<SmartData::TokenPath>::insert
template std::vector<SmartData::TokenPath>::iterator std::vector<SmartData::TokenPath>::insert(iterator, const SmartData::TokenPath&);


