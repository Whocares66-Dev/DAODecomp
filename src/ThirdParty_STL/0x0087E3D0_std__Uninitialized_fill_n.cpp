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

struct Elem2 { short d; bool operator==(const Elem2& o) const { return d == o.d; } bool operator<(const Elem2& o) const { return d < o.d; } };
// FUNCTION: 0x0087E3D0 std::vector<Elem2>::_Ufill
template class std::vector<Elem2>;
