#include <algorithm>
namespace Math { struct VectorUA4f { float x,y,z,w; VectorUA4f(const void*); VectorUA4f& operator=(const VectorUA4f& rhs) { this->VectorUA4f::VectorUA4f(&rhs); return *this; } }; }
struct Color4 { unsigned c0,c1,c2,c3; };
namespace D3DDriver { class D3DUmbraRenderer { public: struct DebugLine { Math::VectorUA4f from,to; Color4 color; }; }; }
typedef D3DDriver::D3DUmbraRenderer::DebugLine DL;
// FUNCTION: 0x00877760 std::_Copy_backward_opt
// Copy DebugLine elements backward, assigning the two vector members and color words.
template DL* std::_Copy_backward_opt<DL*, DL*>(DL*, DL*, DL*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
