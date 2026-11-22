// The verified record header supplies std::wstring. Keep the unused VC8
// wide-string typedef separate while loading vector's internal dependencies.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Online/DatedRecord.h"

// FUNCTION: 0x00482530 std::vector<Online::DatedRecord>::_Buy
template class std::vector<Online::DatedRecord >;
