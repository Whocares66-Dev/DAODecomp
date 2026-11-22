// The verified record header supplies std::wstring. Keep the unused VC8
// wide-string typedef separate while loading vector's internal dependencies.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Online/DatedRecord.h"

// FUNCTION: 0x0048C8C0 std::vector<Online::DatedRecord>::_Ufill
template class std::vector<Online::DatedRecord>;
