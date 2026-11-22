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
#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)
#include <string.h>

namespace std {
template<> inline void _Rotate<GraphicsStructures::ExportValue*, int, GraphicsStructures::ExportValue>(
    GraphicsStructures::ExportValue* _First, GraphicsStructures::ExportValue* _Mid,
    GraphicsStructures::ExportValue* _Last, int*, GraphicsStructures::ExportValue*)
{
    int _Shift = _Mid - _First;
    int _Count = _Last - _First;
    for (int _Factor = _Shift; _Factor != 0; ) {
        int _Tmp = _Count % _Factor;
        _Count = _Factor, _Factor = _Tmp;
    }
    if (_Count < _Last - _First)
        for (; 0 < _Count; --_Count) {
            GraphicsStructures::ExportValue* _Hole = _First + _Count;
            GraphicsStructures::ExportValue* _Next = _Hole;
            // Keep the trivial value copy in storage without SIMD alignment.
            int _Holeval[sizeof(GraphicsStructures::ExportValue) / sizeof(int)];
            memcpy(_Holeval, _Hole, sizeof(_Holeval));
            GraphicsStructures::ExportValue* _Next1 = _Next + _Shift == _Last ? _First : _Next + _Shift;
            while (_Next1 != _Hole) {
                memcpy(_Next, _Next1, sizeof(_Holeval));
                _Next = _Next1;
                _Next1 = _Shift < _Last - _Next1 ? _Next1 + _Shift
                    : _First + (_Shift - (_Last - _Next1));
            }
            memcpy(_Next, _Holeval, sizeof(_Holeval));
        }
}
}

// FUNCTION: 0x00565BC0 std::_Rotate<GraphicsStructures::ExportValue*>
void* g_0_0 = (void*)(void(*)(GraphicsStructures::ExportValue*,GraphicsStructures::ExportValue*,GraphicsStructures::ExportValue*,int*,GraphicsStructures::ExportValue*))&std::_Rotate<GraphicsStructures::ExportValue*,int,GraphicsStructures::ExportValue >;
