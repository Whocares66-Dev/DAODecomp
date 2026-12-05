#include "PCH/GraphicsPCH.h"
#include "SpeedTree/DrawFadedInstances.h"
#include "SpeedTree.h"
#include "SpeedTree/FartherFromPoint.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "Math/Vector3.h"
#include <intrin.h>

extern Math::Vector4f g_speedTreeCameraPosition;
extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

using GraphicsStructures::SpeedTreeInstance;
using GraphicsStructures::SpeedTreeModel;

// FUNCTION: 0x00534CF0
void __cdecl SpeedTree::DrawFadedInstances(void *renderContext)
{
    __declspec(align(16)) FartherFromPoint pred;
    pred.x = g_speedTreeCameraPosition.x;
    pred.y = g_speedTreeCameraPosition.y;
    pred.z = g_speedTreeCameraPosition.z;
    g_fadedTreeInstances.Sort(pred);

    SpeedTreeInstance **begin;
    SpeedTreeInstance **end;
    g_fadedTreeInstances.GetRange(&begin, &end);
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
            SpeedTreeModel *model = inst->model;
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
