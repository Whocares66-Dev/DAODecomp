// Candidate for 0x0052DE10
// GraphicsStructures::SpeedTreeModel::DrawLeafInstance.

// The geometry headers use namespaces for the nested SDK and model types.
#include "Graphics/GraphicsDriver.h"
#define CSpeedTreeRT SpeedTreeGeometryTypes
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h" // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h" // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeInstance.h"           // verified class header (tools/adopt.py)

extern bool g_inUmbraDepthPass;

namespace Graphics
{
class GraphicsDriver;
GraphicsDriver *__cdecl GetCurrentDriver();

class MaterialObjectInstance
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void DrawWith(void *mesh, void *view, int flag);
};

} // namespace Graphics
namespace GraphicsStructures
{

typedef SpeedTreeModel::KindGeometry KindGeometry;
typedef SpeedTreeModel::LodMeshArray LodMeshArray;

__forceinline void *SpeedTreeModel::LodMeshArray::GetAt(unsigned int index)
{
    if (index >= count)
        return &s_default;
    return data + index;
}

static __forceinline LodMeshArray &GetLodMeshes(KindGeometry *geometry)
{
    return reinterpret_cast<LodMeshArray &>(geometry->indices);
}

} // namespace GraphicsStructures
__declspec(noinline) inline void GraphicsStructures::SpeedTreeInstance::GetKindLod(int kind, int *level, float *alpha,
                                                                                   int slot)
{
    switch (kind)
    {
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

namespace GraphicsStructures
{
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
        void *value = *static_cast<void **>(GetLodMeshes(geom).GetAt(level));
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
            selectedMaterial->DrawWith(value, drawArg, 1);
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
        void *value = *static_cast<void **>(GetLodMeshes(geom).GetAt(level));
        if (value != 0)
        {
            Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
            double d = alpha * 255.0;
            drv->SetRenderState(9, (unsigned int)d);
            selectedMaterial->DrawWith(value, drawArg, 1);
        }
    }
}

} // namespace GraphicsStructures
