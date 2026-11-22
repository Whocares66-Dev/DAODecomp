#include <algorithm>
#include <cstring>
#include "GraphicsStructures/ExportValue.h"
namespace GraphicsStructures {
inline bool operator<(ExportValue& left, const ExportValue& right) {
    return left.operator<((void*)&right);
}
}
namespace std {
template<> inline void swap(GraphicsStructures::ExportValue& left, GraphicsStructures::ExportValue& right) {
    int temporary[sizeof(GraphicsStructures::ExportValue) / sizeof(int)];
    memcpy(temporary, &left, sizeof(left));
    memcpy(&left, &right, sizeof(left));
    memcpy(&right, temporary, sizeof(right));
}
}
// FUNCTION: 0x005661A0 std::_Med3<GraphicsStructures::ExportValue*>
template void std::_Med3(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*);
