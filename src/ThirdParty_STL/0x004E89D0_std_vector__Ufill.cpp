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

struct Elem14 { std::vector<int> v; int d[1];   bool operator==(const Elem14& o) const { return d[0] == o.d[0]; } bool operator<(const Elem14& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004E89D0 std::vector<Elem14>::_Ufill
template class std::vector<Elem14 >;
