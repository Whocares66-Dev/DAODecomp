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

struct Resources { int d[1];   bool operator==(const Resources& o) const { return d[0] == o.d[0]; } bool operator<(const Resources& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005ABD70 std::vector<Resources>::push_back
template class std::vector<Resources >;
