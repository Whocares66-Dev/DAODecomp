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

struct Elem148 { int d[37];   bool operator==(const Elem148& o) const { return d[0] == o.d[0]; } bool operator<(const Elem148& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00475300 std::_Allocate<Elem148*>
void* g_0_0 = (void*)(Elem148*(*)(unsigned int,Elem148*))&std::_Allocate<Elem148 >;
