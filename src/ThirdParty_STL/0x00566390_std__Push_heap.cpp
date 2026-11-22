#include <algorithm>
#include <string.h>
#include "GraphicsStructures/ExportValue.h"

// VC8 passes the heap value as an unaligned, by-value stack copy.
// Keep the verified type for object access and use word storage for that ABI slot.
template<class T> struct HeapStackValue {
    int words[sizeof(T) / sizeof(int)];
    __forceinline T& Get() { return *reinterpret_cast<T*>(words); }
};

namespace std {
// FUNCTION: 0x00566390 std::_Push_heap<GraphicsStructures::ExportValue*,int,GraphicsStructures::ExportValue>
template<> void _Push_heap(GraphicsStructures::ExportValue* first, int hole, int top,
    HeapStackValue<GraphicsStructures::ExportValue> value) {
    for (int parent = (hole - 1) / 2;
         top < hole && first[parent].operator<(&value.Get());
         parent = (hole - 1) / 2) {
        memcpy(first + hole, first + parent, sizeof(value));
        hole = parent;
    }
    memcpy(first + hole, &value.Get(), sizeof(value));
}
}
