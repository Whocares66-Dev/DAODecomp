#include "GraphicsStructures/SpeedTreeModel.h"
#include "CSpeedWind.h"
#include "Resources.h"
#include <windows.h>
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Renderer/RenderContext.h"

extern unsigned int DAT_00AF046C;

extern bool g_inUmbraDepthPass;
extern float g_cutoffFade;

namespace Graphics
{

GraphicsDriver *__cdecl GetCurrentDriver();
} // namespace Graphics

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
    if (CSpeedTreeRT::LoadTree(static_cast<const unsigned char *>(res.Data()), res.Size()))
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
    static_cast<Renderer::RenderContext *>(drawArg_00)->speedTreeInstance = static_cast<SpeedTreeInstance *>(pvVar4);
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
                selectedMaterial->SetSemanticOverride(0, 0);
            }
            if (g_inUmbraDepthPass)
            {
                void *ov = (selectedKind == 1) ? field_0xD20 : field_0xD24;
                if (ov == 0)
                {
                    return;
                }
                selectedMaterial->SetSemanticOverride(ov, 1);
            }
            if (selectedKind == 2 && field_0xD4C != 0)
            {
                int v = (int)(unsigned)(alpha * 255.0);
                ((int *)field_0xD4C)[1] = v;
                Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
                drv->SetRenderState(9, v);
            }
            selectedMaterial->Render(meshVal, drawArg_00, reinterpret_cast<void *>(1));
        }
    }
}

extern bool g_inUmbraDepthPass;

namespace Graphics
{
class GraphicsDriver;
GraphicsDriver *__cdecl GetCurrentDriver();
} // namespace Graphics
namespace GraphicsStructures
{

typedef SpeedTreeModel::KindGeometry KindGeometry;
typedef SpeedTreeModel::LodMeshArray LodMeshArray;

static __forceinline void *GetLeafLodAt(LodMeshArray &meshes, unsigned int index)
{
    if (index >= meshes.count)
        return &LodMeshArray::s_default;
    return meshes.data + index;
}

static __forceinline LodMeshArray &GetLodMeshes(KindGeometry *geometry)
{
    return reinterpret_cast<LodMeshArray &>(geometry->indices);
}

} // namespace GraphicsStructures
namespace GraphicsStructures
{
// From src/Rendering/0x0052DE10_GraphicsStructures_SpeedTreeModel_DrawLeafInstance.cpp
// FUNCTION: 0x0052DE10
void SpeedTreeModel::DrawLeafInstance(SpeedTreeInstance *instance, void *drawArg)
{
    if (g_inUmbraDepthPass)
    {
        return;
    }
    float alpha = 0.0f;
    int level = 0;
    instance->GetKindLod(selectedKind, &level, &alpha, 0);
    KindGeometry *geom = currentGeometry;
    unsigned int count = geom->indices.count;
    if (level >= (int)count)
    {
        level = count - 1;
    }
    if (level > -1)
    {
        void *value = *static_cast<void **>(GetLeafLodAt(GetLodMeshes(geom), level));
        if (value != 0)
        {
            if (field_0xD50 != 0)
            {
                double d = alpha * 255.0;
                unsigned int v = (unsigned int)d;
                field_0xD50[1] = v;
                Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
                drv->SetRenderState(9, v);
            }
            selectedMaterial->Render(value, drawArg, reinterpret_cast<void *>(1));
        }
    }

    instance->GetKindLod(selectedKind, &level, &alpha, 1);
    geom = currentGeometry;
    count = geom->indices.count;
    if (level >= (int)count)
    {
        level = count - 1;
    }
    if (level > -1)
    {
        void *value = *static_cast<void **>(GetLeafLodAt(GetLodMeshes(geom), level));
        if (value != 0)
        {
            Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
            double d = alpha * 255.0;
            drv->SetRenderState(9, (unsigned int)d);
            selectedMaterial->Render(value, drawArg, reinterpret_cast<void *>(1));
        }
    }
}

} // namespace GraphicsStructures
