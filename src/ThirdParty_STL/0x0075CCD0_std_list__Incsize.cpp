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

struct Elem52 { int d[13];   bool operator==(const Elem52& o) const { return d[0] == o.d[0]; } bool operator<(const Elem52& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0075CCD0 std::list<Elem52>::_Incsize
template class std::list<Elem52 >;
