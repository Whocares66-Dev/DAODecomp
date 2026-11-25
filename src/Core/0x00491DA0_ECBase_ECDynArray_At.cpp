// ECDynArray<LockerUploadRequest>::At: the header's At body; the out-of-range element is the array's s_default, which
// the address library names g_defaultLockerUploadRequest (0x00C2AFC8; its sibling 0x00C2B030 is
// ECDynArray<LockerDownloadRequest>::s_default). Spelled out under the library's name until it is renamed.
#include "LockerUploadRequest.h"
#include "ECBase/ECDynArray.h"

extern LockerUploadRequest g_defaultLockerUploadRequest;

// FUNCTION: 0x00491DA0
template<> void* ECBase::ECDynArray<LockerUploadRequest>::At(unsigned int n)
{
    if (n < this->size()) return &std::vector<LockerUploadRequest>::operator[](n);
    return &g_defaultLockerUploadRequest;
}
