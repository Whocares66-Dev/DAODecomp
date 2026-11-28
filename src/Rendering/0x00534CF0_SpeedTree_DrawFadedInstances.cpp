#include <intrin.h>
// Isolate the render-context dependency's older vector declaration.
#include "Renderer/RenderContext.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/MaterialStateOverride.h"
// The instance header carries only a billboard-facing model declaration.
// Graphics.h already declares Graphics::IAnimatable as a nested class.
#define SpeedTreeModel BillboardSpeedTreeModel
#include "GraphicsStructures/SpeedTreeInstance.h" // verified class header (tools/adopt.py)
#undef SpeedTreeModel
// Candidate for 0x00534CF0 SpeedTree::DrawFadedInstances.

struct Vec3
{
    float x;
    float y;
    float z;
};

// The embedded override starts at +0xB4 in the material instance.
#pragma pack(push, 4)
class MaterialObjectInstance
{
    char pad0[0xb4];

  public:
    Graphics::MaterialStateOverride stateOverride;
};
#pragma pack(pop)

namespace GraphicsStructures
{
class SpeedTreeModel;

class SpeedTreeModel
{
  public:
    bool SelectKind(int kind);
    void DrawInstance(SpeedTreeInstance *instance, void *drawArg);

  private:
    char pad0[0xd28];

  public:
    MaterialObjectInstance *branchMaterial;
    MaterialObjectInstance *frondMaterial;
    MaterialObjectInstance *leafCardMaterial;
    MaterialObjectInstance *leafMeshMaterial;
};
} // namespace GraphicsStructures

class SpeedTree
{
  public:
    void SortInstancesFarToNear(float *point);
    static void __cdecl DrawFadedInstances(void *renderContext);
};

class VectorRangeHolder
{
  public:
    template <class T> void GetVectorRange(T **outBegin, T **outEnd);
};

extern Vec3 g_speedTreeCameraPosition;

extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

using GraphicsStructures::SpeedTreeInstance;
using GraphicsStructures::SpeedTreeModel;

// FUNCTION: 0x00534CF0
void __cdecl SpeedTree::DrawFadedInstances(void *renderContext)
{
    __declspec(align(16)) Vec3 pos;
    pos.x = g_speedTreeCameraPosition.x;
    pos.y = g_speedTreeCameraPosition.y;
    pos.z = g_speedTreeCameraPosition.z;
    reinterpret_cast<SpeedTree *>(&g_fadedTreeInstances)->SortInstancesFarToNear((float *)&pos);

    SpeedTreeInstance **begin;
    SpeedTreeInstance **end;
    reinterpret_cast<VectorRangeHolder *>(&g_fadedTreeInstances)->GetVectorRange(&begin, &end);
    SpeedTreeInstance *inst;
    bool visible;
    if (begin >= end)
        goto finish;

    // Peel the visibility query so VC8 shares the body without loop padding.
    inst = *begin;
    visible = inst->IsVisible();
    goto tested;

    do
    {
        inst = *begin;
        visible = inst->IsVisible();
    tested:
        if (visible)
        {
            SpeedTreeModel *model = reinterpret_cast<SpeedTreeModel *>(inst->model);
            Graphics::MaterialStateOverride *mat;
            if (model->SelectKind(1))
            {
                mat = &model->branchMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
            if (model->SelectKind(2))
            {
                Graphics::MaterialStateOverride *mat = &model->frondMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
            if (model->SelectKind(4))
            {
                Graphics::MaterialStateOverride *mat = &model->leafCardMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
            if (model->SelectKind(8))
            {
                Graphics::MaterialStateOverride *mat = &model->leafMeshMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
        }
        ++begin;
    } while (begin < end);
    // Keep the loop's final comparison separate from the initial range guard.
    _ReadWriteBarrier();
finish:
    g_fadedTreeInstances.Clear(false);
}
