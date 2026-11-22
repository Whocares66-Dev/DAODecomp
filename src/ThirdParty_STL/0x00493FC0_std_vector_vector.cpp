// Keep the VC8 string typedef separate from the verified header's string class.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include <string>
#include "LockerUploadRequest.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}

// Constructs an empty array, then fills it only when the requested count is nonzero.
// Identity: LockerManager::LockerManager (0x004940A0) constructs its +0x2904 object here;
// StartUpload (0x004945C0) and LockerCallback (0x00495F10) pass that same object to
// ECBase::ECDynArray<LockerUploadRequest>::At (0x00491DA0).
// The address-library label std::vector<LockerUploadRequest>::vector needs correction.
// FUNCTION: 0x00493FC0
ECBase::ECDynArray<LockerUploadRequest>::ECDynArray(unsigned int count) {
    if (count > 0)
        resize(count, LockerUploadRequest());
}
