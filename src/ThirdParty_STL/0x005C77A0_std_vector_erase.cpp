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

namespace SmartData { struct TokenPath { std::wstring w; int d[28];  ~TokenPath(); bool operator==(const TokenPath& o) const { return d[0] == o.d[0]; } bool operator<(const TokenPath& o) const { return d[0] < o.d[0]; } }; TokenPath::~TokenPath() {} }
// FUNCTION: 0x005C77A0 std::vector<SmartData::TokenPath>::erase
template class std::vector<SmartData::TokenPath >;
