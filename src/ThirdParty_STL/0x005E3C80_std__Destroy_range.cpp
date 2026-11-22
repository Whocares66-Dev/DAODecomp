#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> struct ECDynArray { int data[4]; ~ECDynArray(); };
template<> ECDynArray<ECString>::~ECDynArray() { ((std::vector<ECString>*)this)->~vector(); }
}
namespace std {
template<class T> void __stdcall _Destroy_range(T* first, T* last) {
    for (; first != last; ++first) first->~T();
}
}
// FUNCTION: 0x005E3C80 std::_Destroy_range<ECBase::ECDynArray<ECBase::ECString>*>
template void std::_Destroy_range<ECBase::ECDynArray<ECBase::ECString>>(ECBase::ECDynArray<ECBase::ECString>*, ECBase::ECDynArray<ECBase::ECString>*);
