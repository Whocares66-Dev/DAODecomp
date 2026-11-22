// Keep vector's internal wide-string typedef distinct from the verified record type.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Online/DatedRecord.h"
// FUNCTION: 0x0048C900 std::vector<Online::DatedRecord>::erase
template class std::vector<Online::DatedRecord>;
