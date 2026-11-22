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

// This instantiation copies the original four-word records; keep the verified
// Elem16 declaration while expressing the legacy record stride explicitly.
// FUNCTION: 0x00503C00 std::_Copy_opt<Elem16*>
namespace std {
template<> Elem16* _Copy_opt<Elem16*, Elem16*>(
    Elem16* first, Elem16* last, Elem16* dest,
    random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    typedef pair<pair<int, int>, pair<int, int> > Record;
    Record* src = reinterpret_cast<Record*>(first);
    Record* end = reinterpret_cast<Record*>(last);
    Record* dst = reinterpret_cast<Record*>(dest);
    Record* result = dst + (end - src);
    for (; src != end; ++dst, ++src) {
        *dst = *src;
    }
    return reinterpret_cast<Elem16*>(result);
}
}