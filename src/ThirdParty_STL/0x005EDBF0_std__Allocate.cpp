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

struct Elem44 { int d[11];   bool operator==(const Elem44& o) const { return d[0] == o.d[0]; } bool operator<(const Elem44& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005EDBF0 std::_Allocate<Elem44*>
void* g_0_0 = (void*)(Elem44*(*)(unsigned int,Elem44*))&std::_Allocate<Elem44 >;
