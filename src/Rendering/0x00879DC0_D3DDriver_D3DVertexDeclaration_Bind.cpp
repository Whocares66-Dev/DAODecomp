// Candidate for 0x00879DC0 D3DDriver::D3DVertexDeclaration::Bind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {

class D3DStateCache {
public:
    void SetVertexDeclaration(void* declaration, bool force);
};

class D3DVertexDeclaration {
public:
    int unk0[4];
    void* d3dDeclaration;   // +0x10
    void Bind(D3DStateCache* stateCache);
};

}

// FUNCTION: 0x00879DC0
void D3DDriver::D3DVertexDeclaration::Bind(D3DStateCache* stateCache)
{
    stateCache->SetVertexDeclaration(d3dDeclaration, false);
}
