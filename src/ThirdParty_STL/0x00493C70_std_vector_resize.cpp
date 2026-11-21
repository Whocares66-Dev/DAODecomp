#include <algorithm>
class LockerDownloadRequest { public: ~LockerDownloadRequest(); int data[18]; };
struct OnlineRec48 { LockerDownloadRequest request; bool operator==(const OnlineRec48& o) const { return this == &o; } bool operator<(const OnlineRec48& o) const { return this < &o; } };
namespace std { template<class In, class Out> Out* _Copy(In*, In*, Out*); }
namespace stdext { using std::_Copy; }
#define unchecked_copy _Copy
#include <vector>
#undef unchecked_copy
// FUNCTION: 0x00493C70 std::vector<OnlineRec48>::resize
template class std::vector<OnlineRec48>;
