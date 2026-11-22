#include <algorithm>
#include <functional>
#include "GraphicsStructures/ExportValue.h"
#pragma pack(pop)
namespace std { template<> inline bool less<GraphicsStructures::ExportValue>::operator()(const GraphicsStructures::ExportValue& left, const GraphicsStructures::ExportValue& right) const { return const_cast<GraphicsStructures::ExportValue&>(left).operator<(const_cast<GraphicsStructures::ExportValue*>(&right)); } }
namespace std { template<> inline void swap<GraphicsStructures::ExportValue>(GraphicsStructures::ExportValue& left, GraphicsStructures::ExportValue& right) { struct Storage { unsigned int words[sizeof(GraphicsStructures::ExportValue) / sizeof(unsigned int)]; }; Storage temp = reinterpret_cast<Storage&>(left); reinterpret_cast<Storage&>(left) = reinterpret_cast<Storage&>(right); reinterpret_cast<Storage&>(right) = temp; } }
// FUNCTION: 0x00566D80 std::_Unguarded_partition<GraphicsStructures::ExportValue*>
template std::pair<GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*> std::_Unguarded_partition(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, std::less<GraphicsStructures::ExportValue>);
