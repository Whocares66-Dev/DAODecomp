#include <memory>
namespace Math {
struct VectorUA4f {
    float x, y, z, w;
    VectorUA4f(const void* src);
};
}
namespace D3DDriver {
class D3DUmbraRenderer {
public:
    struct DebugLine {
        Math::VectorUA4f a, b;
        struct { int x, y, z, w; } color;
        DebugLine(const DebugLine& other) : a(&other.a), b(&other.b), color(other.color) {}
    };
};
}
// FUNCTION: 0x00877B30 std::_Uninit_copy<D3DDriver::D3DUmbraRenderer::DebugLine*,D3DDriver::D3DUmbraRenderer::DebugLine*,std::allocator<D3DDriver::D3DUmbraRenderer::DebugLine>>
template D3DDriver::D3DUmbraRenderer::DebugLine* std::_Uninit_copy(D3DDriver::D3DUmbraRenderer::DebugLine*, D3DDriver::D3DUmbraRenderer::DebugLine*, D3DDriver::D3DUmbraRenderer::DebugLine*, std::allocator<D3DDriver::D3DUmbraRenderer::DebugLine>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
