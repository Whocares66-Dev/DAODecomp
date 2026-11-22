// Keep the verified header's std::wstring declaration separate from VC8's typedef.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Online/DatedRecord.h"

// FUNCTION: 0x0048C980 std::vector<Online::DatedRecord>::_Ucopy
template class std::vector<Online::DatedRecord>;
