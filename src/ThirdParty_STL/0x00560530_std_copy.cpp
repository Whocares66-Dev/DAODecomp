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

struct Elem24 { int d[9]; Elem24& operator=(const Elem24& o) { for (int i=0;i<9;++i) d[i]=o.d[i]; return *this; } bool operator==(const Elem24& o) const { return d[0] == o.d[0]; } bool operator<(const Elem24& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00560530 std::copy<Elem24*>
void* g_0_0 = (void*)(Elem24*(*)(Elem24*, Elem24*, Elem24*))&std::copy<Elem24*, Elem24*>;
void* g_0_1 = (void*)(Elem24*(*)(Elem24*, Elem24*, Elem24*))&stdext::unchecked_copy<Elem24*, Elem24*>;
