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

struct Elem64 { int d[16]; bool operator==(const Elem64& o) const { return d[0] == o.d[0]; } bool operator<(const Elem64& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x005380E0 std::_Allocate<Elem64*>
void* g_0_0 = (void*)(Elem64*(*)(unsigned int,Elem64*))&std::_Allocate<Elem64>;
