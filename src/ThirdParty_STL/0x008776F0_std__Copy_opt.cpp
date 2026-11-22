#include <algorithm>
#include "Math/VectorUA4f.h"
namespace D3DDriver {
class D3DUmbraRenderer {
public:
 struct Quad4i { int x,y,z,w; };
 struct DebugLine {
  Math::VectorUA4f a,b;
  Quad4i c;
  __forceinline DebugLine& operator=(const DebugLine& o) {
   a.Math::VectorUA4f::VectorUA4f((const void*)&o.a);
   b.Math::VectorUA4f::VectorUA4f((const void*)&o.b);
   c=o.c;
   return *this;
  }
 };
};
}
// FUNCTION: 0x008776F0 std::_Copy_opt<D3DDriver::D3DUmbraRenderer::DebugLine*>
template D3DDriver::D3DUmbraRenderer::DebugLine* std::_Copy_opt(
 D3DDriver::D3DUmbraRenderer::DebugLine*,D3DDriver::D3DUmbraRenderer::DebugLine*,D3DDriver::D3DUmbraRenderer::DebugLine*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
