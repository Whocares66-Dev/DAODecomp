#include <algorithm>
namespace Math {
struct VectorUA4f { float x,y,z,w; VectorUA4f(const void*); VectorUA4f& operator=(const VectorUA4f& rhs) { this->VectorUA4f::VectorUA4f(&rhs); return *this; } };
}
namespace D3DDriver {
class D3DUmbraRenderer { public:
__declspec(align(16)) struct DebugLine {
 Math::VectorUA4f from, to;
 struct Color { unsigned c0,c1,c2,c3; } color;
};
};
}
// FUNCTION: 0x00877870 std::_Fill<D3DDriver::D3DUmbraRenderer::DebugLine*,D3DDriver::D3DUmbraRenderer::DebugLine>
template void std::_Fill<D3DDriver::D3DUmbraRenderer::DebugLine*, D3DDriver::D3DUmbraRenderer::DebugLine>(D3DDriver::D3DUmbraRenderer::DebugLine*, D3DDriver::D3DUmbraRenderer::DebugLine*, const D3DDriver::D3DUmbraRenderer::DebugLine&);



