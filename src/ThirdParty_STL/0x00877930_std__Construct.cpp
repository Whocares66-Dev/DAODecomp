#include <memory>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DUmbraRenderer.h"  // verified class header (tools/adopt.py)
namespace {
struct DebugLineConstruction {
    Math::VectorUA4f a, b;
    struct Color { int x, y, z, w; } color;
    DebugLineConstruction(const DebugLineConstruction& other)
        : a(&other.a), b(&other.b), color(other.color) {}
};
}
// FUNCTION: 0x00877930 std::_Construct<D3DDriver::DebugLine,D3DDriver::DebugLine>
namespace std {
template<> void _Construct(D3DDriver::DebugLine* dest, const D3DDriver::DebugLine& other) {
    void* storage = dest;
    ::new (storage) DebugLineConstruction(*reinterpret_cast<const DebugLineConstruction*>(&other));
}
}





