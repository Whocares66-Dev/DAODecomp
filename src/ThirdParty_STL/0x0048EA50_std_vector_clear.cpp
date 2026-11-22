// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Online/DatedRecord.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0048EA50 std::vector<Online::DatedRecord>::clear
template class std::vector<Online::DatedRecord >;
