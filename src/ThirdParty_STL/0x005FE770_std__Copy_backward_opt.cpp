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
#include "Elem16.h"  // verified class header (tools/adopt.py)

// This instantiation copies the original four-word records using their binary stride.
namespace std {
template<> inline Elem16* _Copy_backward_opt<Elem16*, Elem16*>(
    Elem16* first, Elem16* last, Elem16* dest,
    random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    typedef int RecordWords[4];
    RecordWords* begin = reinterpret_cast<RecordWords*>(first);
    RecordWords* end = reinterpret_cast<RecordWords*>(last);
    RecordWords* out = reinterpret_cast<RecordWords*>(dest);
    RecordWords* result = out - (end - begin);
    while (begin != end) {
        --out;
        --end;
        memcpy(out, end, sizeof(RecordWords));
    }
    return reinterpret_cast<Elem16*>(result);
}
}

// FUNCTION: 0x005FE770 std::_Copy_backward_opt<Elem16*>
void* g_0_0 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16* >;
void* g_0_1 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(Elem16*(*)(Elem16*,Elem16*,Elem16*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Elem16*,Elem16*,std::forward_iterator_tag >;
