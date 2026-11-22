#include <algorithm>
#include "AddInRecord.h"

__forceinline bool HeapLess(AddInRecord a, AddInRecord b)
{
    return a.sortKey < b.sortKey;
}

namespace std {
// FUNCTION: 0x005F2F50 std::_Push_heap<AddInRecord*>
template<> void _Push_heap(AddInRecord* _First, int _Hole, int _Top, AddInRecord _Val)
{
    for (int _Idx = (_Hole - 1) / 2;
        _Top < _Hole && HeapLess(*(_First + _Idx), _Val);
        _Idx = (_Hole - 1) / 2)
    {
        (_First + _Hole)->operator=(_First + _Idx);
        _Hole = _Idx;
    }
    (_First + _Hole)->operator=(&_Val);
}
}
