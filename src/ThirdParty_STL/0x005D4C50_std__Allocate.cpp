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

namespace OnlineFeatures { struct Record_0x2A4 { int d[169];   bool operator==(const Record_0x2A4& o) const { return d[0] == o.d[0]; } bool operator<(const Record_0x2A4& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x005D4C50 std::_Allocate<OnlineFeatures::Record_0x2A4*>
void* g_0_0 = (void*)(OnlineFeatures::Record_0x2A4*(*)(unsigned int,OnlineFeatures::Record_0x2A4*))&std::_Allocate<OnlineFeatures::Record_0x2A4 >;
