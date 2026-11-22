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
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace std {
template<> inline Gff4::Template* _Copy_backward_opt(
    Gff4::Template* first, Gff4::Template* last, Gff4::Template* dest,
    forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    while (first != last) {
        --dest;
        --last;
        int* d = reinterpret_cast<int*>(dest);
        const int* s = reinterpret_cast<const int*>(last);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
        d[5] = s[5];
        d[6] = s[6];
        d[7] = s[7];
    }
    return dest;
}
}
// FUNCTION: 0x004DDA00 std::copy_backward<Gff4::Template*>
void* g_0_0 = (void*)(Gff4::Template*(*)(Gff4::Template*,Gff4::Template*,Gff4::Template*))&std::copy_backward<Gff4::Template*,Gff4::Template* >;
void* g_0_1 = (void*)(Gff4::Template*(*)(Gff4::Template*,Gff4::Template*,Gff4::Template*))&stdext::unchecked_copy_backward<Gff4::Template*,Gff4::Template* >;


