// Keep VC8's internal wide-string typedef distinct from the verified class.
#define wstring VC8_wstring
#include <algorithm>
namespace std { template<class In, class Out> Out* _Copy(In*, In*, Out*); }
namespace stdext { using std::_Copy; }
#define unchecked_copy _Copy
#include <vector>
#undef unchecked_copy
#undef wstring
#include "LockerDownloadRequest.h"  // verified class header (tools/adopt.py)
struct OnlineRec48 { LockerDownloadRequest request; bool operator==(const OnlineRec48& o) const { return this == &o; } bool operator<(const OnlineRec48& o) const { return this < &o; } };
// FUNCTION: 0x00493C70 std::vector<OnlineRec48>::resize
template class std::vector<OnlineRec48>;
