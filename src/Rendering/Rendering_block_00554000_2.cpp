#include <windows.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)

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

namespace GraphicsStructures {
const wchar_t* __cdecl GetPrimitiveMaterial(int a, int b, int c);
void __cdecl SetNodeTreeMaterialName(void* node, void* name);
void __cdecl SetPrimitiveMaterialFlags(int wireframe, int flagB);
}

namespace GraphicsStructures {
void __cdecl SetNodeTreeParameter(void* node, void* name, void* value);
void __cdecl SetColor(void* object8, void* color);
}

// The object reaches its node tree after the name is built: the name is the first argument.
static __forceinline void SetNamedParameter(const ECBase::ECString& name, void* object8, void* value)
{
    int iVar2 = (object8 != 0) ? (int)object8 + -8 : 0;
    GraphicsStructures::SetNodeTreeParameter(*(void**)(iVar2 + 0x58), (void*)&name, value);
}

namespace GraphicsStructures {
void __cdecl SetNodeTreeMaterial(void* node, void* materialName);
}

namespace GraphicsStructures {
const wchar_t* __cdecl GetPrimitiveMaterial(bool a, bool b, bool c);
void __cdecl AddNodeTreeRenderFlags(void* node, unsigned int flags);
void __cdecl SetNodeTreeMaterial(void* node, void* materialName);
void __cdecl SetPrimitiveMaterial(void* object8, bool wireframe, bool depthFlag);
}

extern unsigned char g_primitiveMaterialNoD;
extern float g_primitiveAlpha;

// From src/Rendering/0x00556050_GraphicsStructures_SetPrimitiveMaterialFlags.cpp
// FUNCTION: 0x00556050
void __cdecl GraphicsStructures::SetPrimitiveMaterialFlags(int wireframe, int flagB)
{
    g_primitiveMaterialW = (unsigned char)wireframe;
    g_primitiveMaterialNoD = (unsigned char)flagB;
    ECBase::ECString name(GetPrimitiveMaterial(wireframe, flagB, 0));
    SetNodeTreeMaterialName(GetNode(&g_primitiveBoxMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveConeMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveCylinderMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveCapsuleMesh)->child, &name);
    SetNodeTreeMaterialName(GetNode(&g_primitiveSphereMesh)->child, &name);
}

// From src/Rendering/0x00556170_GraphicsStructures_SetColor.cpp
// FUNCTION: 0x00556170
void __cdecl GraphicsStructures::SetColor(void* object8, void* color)
{
    SetNamedParameter("color", object8, color);
}

// From src/Rendering/0x00556250_GraphicsStructures_SetNodeTreeMaterial.cpp
// FUNCTION: 0x00556250
void __cdecl GraphicsStructures::SetNodeTreeMaterial(void* node, void* materialName)
{
    ObjectNode* n = (ObjectNode*)node;
    Graphics::MaterialObjectInstance* mat = n->materialInstance;
    if (mat != 0) {
        Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectManager::Handle local = mgr->GetObject(materialName);
        n->materialInstance->SetMaterialObject(&local);
    }
    unsigned int i = 0;
    for (; i < (unsigned int)n->children.size(); ++i) {
        ObjectNode*& child = n->children[i];
        SetNodeTreeMaterial(child, materialName);
    }
}

// From src/Rendering/0x00556330_GraphicsStructures_SetPrimitiveMaterial.cpp
// FUNCTION: 0x00556330
void __cdecl GraphicsStructures::SetPrimitiveMaterial(void* object8, bool wireframe, bool depthFlag)
{
    static const double s_opaqueAlphaThreshold = 0.9999990000000025;
    ECBase::ECString name(GraphicsStructures::GetPrimitiveMaterial(wireframe, depthFlag, false));
    int base;
    if (object8 != 0) {
        base = (int)object8 - 8;
    } else {
        base = 0;
    }
    GraphicsStructures::SetNodeTreeMaterial(*(void**)(base + 0x58), &name);
    unsigned int flags = 0;
    if (g_primitiveMaterialNoD == 0) {
        flags = 0x80;
    }
    if (g_primitiveAlpha < s_opaqueAlphaThreshold) {
        flags = flags | 0x40;
    }
    if (object8 != 0) {
        base = (int)object8 - 8;
    } else {
        base = 0;
    }
    void* node = *(void**)(base + 0x58);
    GraphicsStructures::AddNodeTreeRenderFlags(node, flags);
}
