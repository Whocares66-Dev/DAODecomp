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

namespace GraphicsStructures { struct ExportValue { int d[12];   bool operator==(const ExportValue& o) const { return d[0] == o.d[0]; } bool operator<(const ExportValue& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00548D20 std::_Uninit_fill_n<GraphicsStructures::ExportValue*>
void* g_0_0 = (void*)(void(*)(GraphicsStructures::ExportValue*,unsigned int,const GraphicsStructures::ExportValue&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GraphicsStructures::ExportValue*,unsigned int,GraphicsStructures::ExportValue >;
void* g_0_1 = (void*)(void(*)(GraphicsStructures::ExportValue*,unsigned int,const GraphicsStructures::ExportValue&,std::allocator<GraphicsStructures::ExportValue >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GraphicsStructures::ExportValue*,unsigned int,GraphicsStructures::ExportValue,std::allocator<GraphicsStructures::ExportValue > >;
void* g_0_2 = (void*)(void(*)(GraphicsStructures::ExportValue*,unsigned int,const GraphicsStructures::ExportValue&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GraphicsStructures::ExportValue*,unsigned int,GraphicsStructures::ExportValue >;
void* g_0_3 = (void*)(void(*)(GraphicsStructures::ExportValue*,unsigned int,const GraphicsStructures::ExportValue&,std::allocator<GraphicsStructures::ExportValue >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GraphicsStructures::ExportValue*,unsigned int,GraphicsStructures::ExportValue,std::allocator<GraphicsStructures::ExportValue > >;
