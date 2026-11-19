// Candidate for 0x00868D10 D3DDriver::D3DGraphicsDriver::SetVertexShader. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {

class D3DStateCache {
public:
    void SetVertexShader(void* vertex_shader, bool force);
};

class D3DGraphicsDriver {
public:
    int pad0[0x1ac / 4];
    D3DStateCache stateCache;
    void SetVertexShader(void* obj);
};

}

// FUNCTION: 0x00868D10
void D3DDriver::D3DGraphicsDriver::SetVertexShader(void* obj)
{
    stateCache.SetVertexShader(*(void**)((char*)obj + 0x18), false);
}
