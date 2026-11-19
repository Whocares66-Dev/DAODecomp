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

struct Elem12 { int d[3];   bool operator==(const Elem12& o) const { return d[0] == o.d[0]; } bool operator<(const Elem12& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00401150 std::copy<Elem12*>
void* g_0_0 = (void*)(Elem12*(*)(Elem12*,Elem12*,Elem12*))&std::copy<Elem12*,Elem12* >;
void* g_0_1 = (void*)(Elem12*(*)(Elem12*,Elem12*,Elem12*))&stdext::unchecked_copy<Elem12*,Elem12* >;
