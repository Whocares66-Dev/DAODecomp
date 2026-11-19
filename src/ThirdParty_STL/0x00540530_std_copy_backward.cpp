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

struct Elem32 { int d[8];  Elem32& operator=(const Elem32& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; return *this; } bool operator==(const Elem32& o) const { return d[0] == o.d[0]; } bool operator<(const Elem32& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00540530 std::copy_backward<Elem32*>
void* g_0_0 = (void*)(Elem32*(*)(Elem32*,Elem32*,Elem32*))&std::copy_backward<Elem32*,Elem32* >;
void* g_0_1 = (void*)(Elem32*(*)(Elem32*,Elem32*,Elem32*))&stdext::unchecked_copy_backward<Elem32*,Elem32* >;
