// Keep the verified header's std::wstring separate from VC8's unused typedef.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "LockerUploadRequest.h"

struct OnlineRec68 {
    LockerUploadRequest request;
    bool operator==(const OnlineRec68& o) const { return request.unk0 == o.request.unk0; }
    bool operator<(const OnlineRec68& o) const { return request.unk0 < o.request.unk0; }
};
// FUNCTION: 0x004927F0 std::vector<OnlineRec68>::_Destroy
template class std::vector<OnlineRec68>;
