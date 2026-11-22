// Keep the SDK's internal wide-string typedef distinct from the verified header.
#define wstring VC8_wstring
#include <algorithm>
namespace std { template<class In, class Out> Out* _Copy(In*, In*, Out*); }
// Adapt the SDK header's newer spelling to the game's three-argument copy helper.
namespace stdext { using std::_Copy; }
#define unchecked_copy _Copy
#include <vector>
#undef unchecked_copy
#undef wstring
#include "LockerDownloadRequest.h"
struct OnlineRec48 { LockerDownloadRequest request; bool operator==(const OnlineRec48& o) const { return this == &o; } bool operator<(const OnlineRec48& o) const { return this < &o; } };
// FUNCTION: 0x004929E0 std::vector<OnlineRec48>::erase
template class std::vector<OnlineRec48>;
