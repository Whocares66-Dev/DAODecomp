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

namespace std {
// This instantiation uses the original binary's 16-byte allocation stride.
template<> inline Elem16* _Allocate<Elem16>(size_t _Count, Elem16*)
{
    if (_Count <= 0)
        _Count = 0;
    else if ((size_t(-1) / _Count) < 16)
        _THROW_NCEE(std::bad_alloc, NULL);
    return (Elem16*)::operator new(_Count * 16);
}
}
// FUNCTION: 0x007F68D0 std::_Allocate<Elem16*>
void* g_0_0 = (void*)(Elem16*(*)(unsigned int,Elem16*))&std::_Allocate<Elem16 >;
