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

struct Elem16 { int d[4];   bool operator==(const Elem16& o) const { return d[0] == o.d[0]; } bool operator<(const Elem16& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007F68D0 std::_Allocate<Elem16*>
void* g_0_0 = (void*)(Elem16*(*)(unsigned int,Elem16*))&std::_Allocate<Elem16 >;
