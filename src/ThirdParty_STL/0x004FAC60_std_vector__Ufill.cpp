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

struct Elem68 { int d[17];   bool operator==(const Elem68& o) const { return d[0] == o.d[0]; } bool operator<(const Elem68& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004FAC60 std::vector<Elem68>::_Ufill
template class std::vector<Elem68 >;
