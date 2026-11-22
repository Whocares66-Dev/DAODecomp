// Candidate for 0x0052DE10 GraphicsStructures::SpeedTreeModel::DrawLeafInstance.

// The geometry headers use namespaces for the nested SDK and model types.
#define CSpeedTreeRT SpeedTreeGeometryTypes
#define SpeedTreeModel SpeedTreeModelTypes
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"  // verified class header (tools/adopt.py)
#undef CSpeedTreeRT
#undef SpeedTreeModel
#define SpeedTreeModel SpeedTreeModelBase
#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#undef SpeedTreeModel

extern bool g_inUmbraDepthPass;

namespace Graphics {
class GraphicsDriver;
GraphicsDriver* __cdecl GetCurrentDriver();

class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual void ToggleFullscreen();
    virtual void SetDisplayMode();
    virtual void CreateSwapChain();
    virtual void CreateDefaultSwapChain();
    virtual void DestroySwapChain();
    virtual void GetDisplaySettings();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void Present();
    virtual void Clear();
    virtual void SetClearColor();
    virtual void SetClearDepth();
    virtual void SetClearStencil();
    virtual void CreateViewport();
    virtual void DestroyViewport();
    virtual void SetScissorRect();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void IsInScene();
    virtual void CreateVertexStream();
    virtual void CreateIndexStream();
    virtual void DestroyStream();
    virtual void CreateIndexedBatch();
    virtual void CreateBatch();
    virtual void CreateBatchWithPrimitive();
    virtual void DestroyBatch();
    virtual void DrawBatch();
    virtual void DrawBatchRange();
    virtual void DrawBatchIndexedRange();
    virtual void CreateEffectFromMemory();
    virtual void CreatePixelShaderFromSource();
    virtual void CreatePixelShaderFromBytecode();
    virtual void CreateVertexShaderFromSource();
    virtual void CreateVertexShaderFromBytecode();
    virtual void DestroyShader();
    virtual void SetPixelShader();
    virtual void SetVertexShader();
    virtual void SetRenderState(int state, unsigned int value);
};

class MaterialObjectInstance {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void DrawWith(void* mesh, void* view, int flag);
};

}
namespace GraphicsStructures {

using SpeedTreeModelTypes::KindGeometry;
using SpeedTreeModelTypes::LodMeshArray;

__forceinline void* LodMeshArray::GetAt(unsigned int index)
{
    if (index >= count)
        return &s_default;
    return data + index;
}

static __forceinline LodMeshArray& GetLodMeshes(KindGeometry* geometry)
{
    return reinterpret_cast<LodMeshArray&>(geometry->indices);
}

class SpeedTreeModel : public SpeedTreeModelBase {
public:
    int pad0[0xba0 / 4];
    KindGeometry* currentGeometry;
    int selectedKind;
    int pad1[(0xd38 - 0xba8) / 4];
    Graphics::MaterialObjectInstance* selectedMaterial;
    int pad2[(0xd50 - 0xd3c) / 4];
    unsigned int* field_0xD50;

    void DrawLeafInstance(SpeedTreeInstance* instance, void* drawArg);
};

}
void GraphicsStructures::SpeedTreeInstance::GetKindLod(int kind, int* level, float* alpha, int slot)
{
    switch (kind) {
    case 1:
        *level = branchLod;
        *alpha = kindAlpha.v[0] / 255.0;
        return;
    case 2:
        *level = frondLod;
        *alpha = kindAlpha.v[1] / 255.0;
        return;
    case 4:
    case 8:
        *level = leafLod[slot];
        *alpha = kindAlpha.v[slot + 2] / 255.0;
        return;
    }
}

namespace GraphicsStructures {
// FUNCTION: 0x0052DE10
void SpeedTreeModel::DrawLeafInstance(SpeedTreeInstance* instance, void* drawArg)
{
    if (g_inUmbraDepthPass) {
        return;
    }
    float alpha = 0.0f;
    int level = 0;
    instance->GetKindLod(selectedKind, &level, &alpha, 0);
    KindGeometry* geom = currentGeometry;
    unsigned int count = geom->indices._Count;
    if (level >= (int)count) {
        level = count - 1;
    }
    if (level > -1) {
        void* value = *static_cast<void**>(GetLodMeshes(geom).GetAt(level));
        if (value != 0) {
            if (field_0xD50 != 0) {
                double d = alpha * 255.0;
                unsigned int v = (unsigned int)d;
                field_0xD50[1] = v;
                Graphics::GraphicsDriver* drv = Graphics::GetCurrentDriver();
                drv->SetRenderState(9, v);
            }
            selectedMaterial->DrawWith(value, drawArg, 1);
        }
    }

    instance->GetKindLod(selectedKind, &level, &alpha, 1);
    geom = currentGeometry;
    count = geom->indices._Count;
    if (level >= (int)count) {
        level = count - 1;
    }
    if (level > -1) {
        void* value = *static_cast<void**>(GetLodMeshes(geom).GetAt(level));
        if (value != 0) {
            Graphics::GraphicsDriver* drv = Graphics::GetCurrentDriver();
            double d = alpha * 255.0;
            drv->SetRenderState(9, (unsigned int)d);
            selectedMaterial->DrawWith(value, drawArg, 1);
        }
    }
}

}
