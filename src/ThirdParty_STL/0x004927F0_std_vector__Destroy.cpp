#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
struct LockerUploadRequest { int d[26]; ~LockerUploadRequest(); };
struct OnlineRec68 { LockerUploadRequest request; bool operator==(const OnlineRec68& o) const { return request.d[0] == o.request.d[0]; } bool operator<(const OnlineRec68& o) const { return request.d[0] < o.request.d[0]; } };
// FUNCTION: 0x004927F0 std::vector<OnlineRec68>::_Destroy
template class std::vector<OnlineRec68>;

