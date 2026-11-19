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

struct Elem44 { int d[11];  Elem44& operator=(const Elem44& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; return *this; } bool operator==(const Elem44& o) const { return d[0] == o.d[0]; } bool operator<(const Elem44& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005EE180 std::copy<Elem44*>
void* g_0_0 = (void*)(Elem44*(*)(Elem44*,Elem44*,Elem44*))&std::copy<Elem44*,Elem44* >;
void* g_0_1 = (void*)(Elem44*(*)(Elem44*,Elem44*,Elem44*))&stdext::unchecked_copy<Elem44*,Elem44* >;
