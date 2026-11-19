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

struct Elem32 { int d[8];   bool operator==(const Elem32& o) const { return d[0] == o.d[0]; } bool operator<(const Elem32& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0053E140 std::_Allocate<Elem32*>
void* g_0_0 = (void*)(Elem32*(*)(unsigned int,Elem32*))&std::_Allocate<Elem32 >;
