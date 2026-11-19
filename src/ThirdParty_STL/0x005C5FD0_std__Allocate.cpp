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

namespace SmartData { struct TokenPath { int d[35];   bool operator==(const TokenPath& o) const { return d[0] == o.d[0]; } bool operator<(const TokenPath& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x005C5FD0 std::_Allocate<SmartData::TokenPath*>
void* g_0_0 = (void*)(SmartData::TokenPath*(*)(unsigned int,SmartData::TokenPath*))&std::_Allocate<SmartData::TokenPath >;
