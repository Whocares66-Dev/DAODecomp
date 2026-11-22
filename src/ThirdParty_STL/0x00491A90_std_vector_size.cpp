// The verified record header supplies std::wstring. Keep the unused VC8
// wide-string typedef separate while loading vector's internal dependencies.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "LockerUploadRequest.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00491A90 std::vector<LockerUploadRequest>::size
template class std::vector<LockerUploadRequest >;
