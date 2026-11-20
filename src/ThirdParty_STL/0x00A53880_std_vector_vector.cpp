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

struct Elem4 { int d[1];   bool operator==(const Elem4& o) const { return d[0] == o.d[0]; } bool operator<(const Elem4& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00A53880 std::vector<Elem4>::vector
template class std::vector<Elem4 >;
