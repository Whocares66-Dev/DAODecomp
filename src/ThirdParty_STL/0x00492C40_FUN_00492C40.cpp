#include "LockerUploadRequest.h"

// Keep the VC8 string typedef separate from the verified header's declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring

template __declspec(noinline) void std::_Fill(
    LockerUploadRequest*, LockerUploadRequest*, const LockerUploadRequest&);

// Preserve the stack cookie for the temporary request. The verified string
// stand-in stores its inline buffer as words and does not trigger /GS by itself.
#pragma strict_gs_check(on)
// Inserts copies of a locker upload request at the given vector position.
// FUNCTION: 0x00492C40 std::vector<LockerUploadRequest>::_Insert_n
template void std::vector<LockerUploadRequest>::_Insert_n(
    iterator, size_type, const LockerUploadRequest&);
