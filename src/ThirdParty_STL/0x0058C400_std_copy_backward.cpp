#include <algorithm>
#include <string>
#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace GraphicsStructures {
struct ModelNodeRecord { int unk00; int unk04; std::wstring name; int unk24; Math::VectorUA4f unk28; __forceinline ModelNodeRecord& operator=(const ModelNodeRecord& rhs) { unk00 = rhs.unk00; unk04 = rhs.unk04; name = rhs.name; unk24 = rhs.unk24; Math::VectorUA4f* dest = &unk28; __assume(dest != 0); dest->Math::VectorUA4f::VectorUA4f(static_cast<const void*>(&rhs.unk28)); return *this; } };
}
// FUNCTION: 0x0058C400 std::_Copy_backward_opt<GraphicsStructures::ModelNodeRecord *,GraphicsStructures::ModelNodeRecord *,std::forward_iterator_tag>
template GraphicsStructures::ModelNodeRecord* std::_Copy_backward_opt<GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*>(GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);





