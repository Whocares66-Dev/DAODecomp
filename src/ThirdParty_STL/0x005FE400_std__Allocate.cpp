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

struct Elem136 { int d[34];   bool operator==(const Elem136& o) const { return d[0] == o.d[0]; } bool operator<(const Elem136& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005FE400 std::_Allocate<Elem136*>
void* g_0_0 = (void*)(Elem136*(*)(unsigned int,Elem136*))&std::_Allocate<Elem136 >;
