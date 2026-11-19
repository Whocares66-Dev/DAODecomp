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
// FUNCTION: 0x005658F0 std::_Rotate<Elem12*>
void* g_0_0 = (void*)(void(*)(Elem12*,Elem12*,Elem12*,int*,Elem12*))&std::_Rotate<Elem12*,int,Elem12 >;
