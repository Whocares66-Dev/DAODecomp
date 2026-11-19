// Candidate for 0x00555890 GraphicsStructures::SetPrimitiveColor. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <new>

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src) throw();
};
}

extern Math::VectorUA4f g_primitiveColor;

namespace GraphicsStructures {
void SetPrimitiveColor(const void* colour);
}

// FUNCTION: 0x00555890
void GraphicsStructures::SetPrimitiveColor(const void* colour)
{
    new (&g_primitiveColor) Math::VectorUA4f(colour);
}
