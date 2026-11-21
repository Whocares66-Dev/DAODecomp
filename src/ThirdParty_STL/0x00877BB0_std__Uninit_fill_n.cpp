#include <algorithm>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
namespace D3DDriver { class D3DUmbraRenderer { public: __declspec(align(16)) struct DebugLine { Math::VectorUA4f a,b; struct { int x,y,z,w; } color; DebugLine(const DebugLine& other): a(&other.a), b(&other.b), color(other.color) {} }; }; }
typedef D3DDriver::D3DUmbraRenderer::DebugLine DebugLine;
// FUNCTION: 0x00877BB0 std::_Uninit_fill_n<D3DDriver::D3DUmbraRenderer::DebugLine*,unsigned int,D3DDriver::D3DUmbraRenderer::DebugLine,std::allocator<D3DDriver::D3DUmbraRenderer::DebugLine>>
template void std::_Uninit_fill_n(DebugLine*, unsigned int, const DebugLine&, std::allocator<DebugLine>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
