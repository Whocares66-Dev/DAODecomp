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
struct Elem4 { int d[1]; bool operator==(const Elem4& o) const { return d[0] == o.d[0]; } bool operator<(const Elem4& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00574F70 std::vector<Elem4>::_Ufill
template class std::vector<Elem4>;
