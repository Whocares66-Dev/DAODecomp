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

struct Elem104 { int d[26];   bool operator==(const Elem104& o) const { return d[0] == o.d[0]; } bool operator<(const Elem104& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00493BC0 std::vector<Elem104>::insert
template class std::vector<Elem104 >;
