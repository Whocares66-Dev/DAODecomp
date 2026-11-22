#define wstring native_wstring
#include <vector>
#include <string>
#undef wstring
#include "LockerUploadRequest.h"
inline LockerUploadRequest& LockerUploadRequest::operator=(const LockerUploadRequest& other)
{
    unk0 = other.unk0;
    unk4 = other.unk4;
    reinterpret_cast<std::native_wstring&>(name8) = reinterpret_cast<const std::native_wstring&>(other.name8);
    reinterpret_cast<std::native_wstring&>(name24) = reinterpret_cast<const std::native_wstring&>(other.name24);
    reinterpret_cast<std::native_wstring&>(name40) = reinterpret_cast<const std::native_wstring&>(other.name40);
    unk5C = other.unk5C;
    unk60 = other.unk60;
    unk64 = other.unk64;
    unk65 = other.unk65;
    unk66 = other.unk66;
    return *this;
}
struct OnlineRec68 {
    LockerUploadRequest request;
    bool operator==(const OnlineRec68& o) const { return this == &o; }
    bool operator<(const OnlineRec68& o) const { return this < &o; }
};
// FUNCTION: 0x00492970 std::vector<OnlineRec68>::erase
template class std::vector<OnlineRec68>;

