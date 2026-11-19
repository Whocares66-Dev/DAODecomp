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

struct GFxValue { int d[4];  GFxValue& operator=(const GFxValue& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; return *this; } bool operator==(const GFxValue& o) const { return d[0] == o.d[0]; } bool operator<(const GFxValue& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005192C0 std::vector<GFxValue>::erase
template class std::vector<GFxValue >;
