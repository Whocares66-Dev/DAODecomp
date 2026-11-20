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

struct Elem8 { int d[2];  ~Elem8() {} bool operator==(const Elem8& o) const { return d[0] == o.d[0]; } bool operator<(const Elem8& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0054A580 std::vector<Elem8>::_Insert_n
template class std::vector<Elem8 >;
