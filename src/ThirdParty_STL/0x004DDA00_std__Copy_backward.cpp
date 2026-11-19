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

namespace Gff4 { struct Template { int d[8];  Template& operator=(const Template& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; return *this; } bool operator==(const Template& o) const { return d[0] == o.d[0]; } bool operator<(const Template& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004DDA00 std::copy_backward<Gff4::Template*>
void* g_0_0 = (void*)(Gff4::Template*(*)(Gff4::Template*,Gff4::Template*,Gff4::Template*))&std::copy_backward<Gff4::Template*,Gff4::Template* >;
void* g_0_1 = (void*)(Gff4::Template*(*)(Gff4::Template*,Gff4::Template*,Gff4::Template*))&stdext::unchecked_copy_backward<Gff4::Template*,Gff4::Template* >;
