#include <vector>
#include <string>

struct LockerUploadRequest {
    int unk0, unk4;
    std::wstring name8, name24, name40;
    int unk5C, unk60;
    unsigned char unk64, unk65, unk66;
    LockerUploadRequest();
    LockerUploadRequest(const LockerUploadRequest&);
    ~LockerUploadRequest();
};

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
