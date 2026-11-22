#include <windows.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    char pad[0x1c];
};
}

struct NodeRef {
    int pad[0x11];
    void* child;   // +0x44
};

// Node lookup receives the handle in ECX.
extern NodeRef* __fastcall GetNode(ResourceHandle* handle);

extern unsigned char g_primitiveMaterialNoD;
extern unsigned char g_primitiveMaterialW;
extern ResourceHandle g_primitiveBoxMesh;
extern ResourceHandle g_primitiveConeMesh;
extern ResourceHandle g_primitiveCylinderMesh;
extern ResourceHandle g_primitiveCapsuleMesh;
extern ResourceHandle g_primitiveSphereMesh;

class GraphicsStructures {
public:
    static const wchar_t* __cdecl GetPrimitiveMaterial(int a, int b, int c);
    static void __cdecl SetNodeTreeMaterialName(void* node, void* name);
    static void __cdecl SetPrimitiveMaterialFlags(int wireframe, int flagB);
};

// FUNCTION: 0x00556050
void __cdecl GraphicsStructures::SetPrimitiveMaterialFlags(int wireframe, int flagB)
{
    g_primitiveMaterialW = (unsigned char)wireframe;
    g_primitiveMaterialNoD = (unsigned char)flagB;
    std::wstring name(GetPrimitiveMaterial(wireframe, flagB, 0));
    SetNodeTreeMaterialName(GetNode(&g_primitiveBoxMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveConeMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveCylinderMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveCapsuleMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveSphereMesh)->child, &name);
}
