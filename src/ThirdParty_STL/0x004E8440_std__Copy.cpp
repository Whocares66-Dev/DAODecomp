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

struct Elem14 { int d[5];   bool operator==(const Elem14& o) const { return d[0] == o.d[0]; } bool operator<(const Elem14& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004E8440 std::copy<Elem14*>
void* g_0_0 = (void*)(Elem14*(*)(Elem14*,Elem14*,Elem14*))&std::copy<Elem14*,Elem14* >;
void* g_0_1 = (void*)(Elem14*(*)(Elem14*,Elem14*,Elem14*))&stdext::unchecked_copy<Elem14*,Elem14* >;
