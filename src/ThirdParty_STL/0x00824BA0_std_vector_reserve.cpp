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

struct Elem32 { int d[8];   bool operator==(const Elem32& o) const { return d[0] == o.d[0]; } bool operator<(const Elem32& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00824BA0 std::vector<Elem32>::reserve
template class std::vector<Elem32 >;
