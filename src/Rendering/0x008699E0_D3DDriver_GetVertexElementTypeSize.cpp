// Candidate for 0x008699E0 D3DDriver::GetVertexElementTypeSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class D3DDriver {
public:
    static int s_vertexElementTypeSizes[17];
    static unsigned int GetVertexElementTypeSize(int type);
};

// FUNCTION: 0x008699E0
unsigned int D3DDriver::GetVertexElementTypeSize(int type)
{
    return s_vertexElementTypeSizes[type];
}
