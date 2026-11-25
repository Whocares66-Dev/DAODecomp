// Candidate for 0x008699E0 D3DDriver::GetVertexElementTypeSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
extern int s_vertexElementTypeSizes[17];
unsigned int GetVertexElementTypeSize(int type);
}

// FUNCTION: 0x008699E0
unsigned int D3DDriver::GetVertexElementTypeSize(int type)
{
    return s_vertexElementTypeSizes[type];
}
