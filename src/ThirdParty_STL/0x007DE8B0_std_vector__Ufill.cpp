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

struct Elem76 { int d[19];   bool operator==(const Elem76& o) const { return d[0] == o.d[0]; } bool operator<(const Elem76& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007DE8B0 std::vector<Elem76>::_Ufill
template class std::vector<Elem76 >;
