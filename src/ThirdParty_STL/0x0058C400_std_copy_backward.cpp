#include <algorithm>
#include <string>
#include <new>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace Math {
struct VectorUA4f { float x, y, z, w; VectorUA4f(const void*) throw(); VectorUA4f& operator=(const VectorUA4f& rhs) { __assume(this != 0); new (this) VectorUA4f(&rhs); return *this; } };
}
namespace GraphicsStructures {
struct ModelNodeRecord { int unk00; int unk04; std::wstring name; int unk24; Math::VectorUA4f unk28; };
}
// FUNCTION: 0x0058C400 std::_Copy_backward_opt<GraphicsStructures::ModelNodeRecord *,GraphicsStructures::ModelNodeRecord *,std::forward_iterator_tag>
template GraphicsStructures::ModelNodeRecord* std::_Copy_backward_opt<GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*>(GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);





