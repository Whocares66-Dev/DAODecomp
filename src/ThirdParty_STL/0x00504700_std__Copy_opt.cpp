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
#include <string.h>

int __cdecl memmove_s(void*dst, size_t dstSize, const void*src, size_t count);

namespace std {
// Copies [_First, _Last) to _Dest with memmove_s when the range is non-empty;
// returns _Dest advanced by the byte count. The two unk arguments are unused
// stack slots of the original (the stand-in signature reproduces its layout).
template<class _InIt, class _OutIt> inline
_OutIt _Copy_opt(int unk1, _InIt _First, int unk2, _InIt _Last, _OutIt _Dest,
    random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    int iVar1 = ((int)_Last - (int)_First) >> 2;
    size_t dstSize = iVar1 * 4;
    _OutIt result = (_OutIt)(dstSize + (int)_Dest);
    if (0 < iVar1)
        memmove_s(_Dest, dstSize, _First, dstSize);
    return result;
}
}

// FUNCTION: 0x00504700 std::_Copy_opt<int*,int*>
template int* std::_Copy_opt<int*,int*>(int, int*, int, int*, int*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
