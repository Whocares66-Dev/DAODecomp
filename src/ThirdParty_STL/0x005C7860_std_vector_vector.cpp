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

namespace SmartData { struct TokenPath { virtual void vf() {} int d[34];  ~TokenPath() {} bool operator==(const TokenPath& o) const { return d[0] == o.d[0]; } bool operator<(const TokenPath& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x005C7860 std::vector<SmartData::TokenPath>::~vector
template class std::vector<SmartData::TokenPath >;
