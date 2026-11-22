// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "LockerUploadRequest.h"

// FUNCTION: 0x00493F20 std::vector<LockerUploadRequest>::push_back
template class std::vector<LockerUploadRequest>;
