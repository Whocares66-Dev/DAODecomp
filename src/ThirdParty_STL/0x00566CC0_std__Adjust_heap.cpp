#include <algorithm>
#include "GraphicsStructures/ExportValue.h"
#pragma pack(push, 4)
struct HeapValue {
    int storage[sizeof(GraphicsStructures::ExportValue) / sizeof(int)];
    operator GraphicsStructures::ExportValue&() { return *reinterpret_cast<GraphicsStructures::ExportValue*>(storage); }
};
#pragma pack(pop)
struct Predicate { int value; bool operator()(GraphicsStructures::ExportValue& a, GraphicsStructures::ExportValue& b) const { return a < &b; } };
// FUNCTION: 0x00566CC0 std::_Adjust_heap
template void std::_Adjust_heap(GraphicsStructures::ExportValue*, int, int, HeapValue, Predicate);
