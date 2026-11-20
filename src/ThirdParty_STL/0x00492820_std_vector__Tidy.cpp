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

struct LockerUploadRequest { int d[26]; ~LockerUploadRequest(); bool operator==(const LockerUploadRequest& o) const { return d[0] == o.d[0]; } bool operator<(const LockerUploadRequest& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00492820 std::vector<LockerUploadRequest>::_Tidy
template class std::vector<LockerUploadRequest>;
