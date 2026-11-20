#include <algorithm>
class LockerDownloadRequest { public: ~LockerDownloadRequest(); int data[18]; };
struct OnlineRec48 { LockerDownloadRequest request; bool operator==(const OnlineRec48& o) const { return this == &o; } bool operator<(const OnlineRec48& o) const { return this < &o; } };
namespace std { template<class In, class Out> Out* _Copy(In*, In*, Out*); }
// Adapt the SDK header's newer spelling to the game's three-argument copy helper.
namespace stdext { using std::_Copy; }
#define unchecked_copy _Copy
#include <vector>
#undef unchecked_copy
// FUNCTION: 0x004929E0 std::vector<OnlineRec48>::erase
template class std::vector<OnlineRec48>;
