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

struct Elem14 { int d[3]; char x[2];   bool operator==(const Elem14& o) const { return d[0] == o.d[0]; } bool operator<(const Elem14& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004E8A10 std::vector<Elem14>::_Ucopy
template class std::vector<Elem14 >;
