// Keep vector's unused wide-string typedef separate from the verified header.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Online/DatedRecord.h"
// FUNCTION: 0x0048CD30 std::vector<Online::DatedRecord>::resize
template class std::vector<Online::DatedRecord>;
