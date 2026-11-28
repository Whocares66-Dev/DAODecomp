#include "GraphicsStructures/SpeedTreeModel.h"
#include "CSpeedWind.h"
#include "Resources.h"
#include <windows.h>
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"
#include "GraphicsStructures/SpeedTreeInstance.h"

extern unsigned int DAT_00AF046C;

extern bool g_inUmbraDepthPass;
extern float g_cutoffFade;

namespace Graphics
{
class GraphicsDriver
{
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

class MaterialObjectInstance
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void DrawWith(void *mesh, void *view, int flag);
    void SetSemanticOverride(void *mat, int clear);
};
GraphicsDriver *__cdecl GetCurrentDriver();
} // namespace Graphics

namespace GraphicsStructures
{
}

__declspec(noinline) inline void GraphicsStructures::SpeedTreeInstance::GetKindLod(int kind, int *level, float *alpha,
                                                                                   int slot)
{
    switch (kind)
    {
    case 1:
        *level = branchLod;
        *alpha = kindAlpha[0] / 255.0;
        return;
    case 2:
        *level = frondLod;
        *alpha = kindAlpha[1] / 255.0;
        return;
    case 4:
    case 8:
        *level = leafLod[slot];
        *alpha = kindAlpha[slot + 2] / 255.0;
        return;
    }
}

// From src/Rendering/0x00531B80_GraphicsStructures_SpeedTreeModel_LoadTree.cpp
// FUNCTION: 0x00531B80
bool GraphicsStructures::SpeedTreeModel::LoadTree(const ECBase::ECString &name, CSpeedWind *speedWind, float width,
                                                  float height)
{
    if ((flags & 0x1000000) != 0)
    {
        return false;
    }
    this->name = name;
    ECBase::ECString path(name);
    EnsureSptExtension(&path);
    Resources res = Resources::Find(&path, DAT_00AF046C);
    if (!res.resource)
    {
        return false;
    }
    if (speedWind)
    {
        CSpeedTreeRT::SetNumWindMatrices(speedWind->GetNumWindMatrices());
    }
    unk1C0 = width;
    unk1C4 = height;
    bool failed = false;
    if (CSpeedTreeRT::LoadTree(res.Data(), res.Size()))
    {
        failed = !SetupMaterials();
    }
    else
    {
        failed = true;
    }
    if (failed)
    {
        ECBase::ECString err(CSpeedTreeRT::GetCurrentError());
        return false;
    }
    flags |= 0x1000000;
    return true;
}

// From
// src/Rendering/0x00530C20_GraphicsStructures_SpeedTreeModel_DrawInstance.cpp
// FUNCTION: 0x00530C20
void GraphicsStructures::SpeedTreeModel::DrawInstance(void *instance, void *drawArg)
{
    void *drawArg_00 = drawArg;
    void *pvVar4 = instance;
    if (g_inUmbraDepthPass && g_cutoffFade < 1.0f)
    {
        return;
    }
    *(void **)((char *)drawArg_00 + 0xec) = pvVar4;
    if (currentGeometry == 0)
    {
        return;
    }
    SetInstanceConstants(instance);
    int kind = selectedKind;
    if (kind == 4 || kind == 8)
    {
        DrawLeafInstance((SpeedTreeInstance *)instance, drawArg);
        return;
    }
    float alpha = 0.0f;
    int level = 0;
    ((SpeedTreeInstance *)pvVar4)->GetKindLod(kind, &level, &alpha, 0);
    SpeedTreeModel::KindGeometry *geom = currentGeometry;
    int count = geom->indices.count;
    if (level >= count)
    {
        level = count - 1;
    }
    if ((float)level >= 0.0f)
    {
        void **mesh = (void **)reinterpret_cast<SpeedTreeModel::LodMeshArray &>(geom->indices).GetAt(level);
        void *meshVal = *mesh;
        if (meshVal != 0)
        {
            if ((flags & 0x20000000) == 0)
            {
                ((Graphics::MaterialObjectInstance *)selectedMaterial)->SetSemanticOverride(0, 0);
            }
            if (g_inUmbraDepthPass)
            {
                void *ov = (selectedKind == 1) ? field_0xD20 : field_0xD24;
                if (ov == 0)
                {
                    return;
                }
                ((Graphics::MaterialObjectInstance *)selectedMaterial)->SetSemanticOverride(ov, 1);
            }
            if (selectedKind == 2 && field_0xD4C != 0)
            {
                int v = (int)(unsigned)(alpha * 255.0);
                ((int *)field_0xD4C)[1] = v;
                Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
                drv->SetRenderState(9, v);
            }
            ((Graphics::MaterialObjectInstance *)selectedMaterial)->DrawWith(meshVal, drawArg_00, 1);
        }
    }
}
