#include <memory>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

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
// FUNCTION: 0x00877930 std::_Construct<D3DDriver::D3DUmbraRenderer::DebugLine,D3DDriver::D3DUmbraRenderer::DebugLine>
template void std::_Construct(D3DDriver::D3DUmbraRenderer::DebugLine*, const D3DDriver::D3DUmbraRenderer::DebugLine&);
