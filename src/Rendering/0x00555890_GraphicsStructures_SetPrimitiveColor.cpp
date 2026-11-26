// Candidate for 0x00555890 GraphicsStructures::SetPrimitiveColor. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

inline void* operator new(size_t, Math::VectorUA4f* destination) throw()
{
    return destination;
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
