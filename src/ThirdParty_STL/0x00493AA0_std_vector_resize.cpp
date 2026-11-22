#define wstring VC8_wstring
#include <vector>
#include <string>
#undef wstring
#include "LockerUploadRequest.h"

struct OnlineRec68 {
    LockerUploadRequest request;
    bool operator==(const OnlineRec68& o) const { return this == &o; }
    bool operator<(const OnlineRec68& o) const { return this < &o; }
};
// FUNCTION: 0x00493AA0 std::vector<OnlineRec68>::resize
template class std::vector<OnlineRec68>;
