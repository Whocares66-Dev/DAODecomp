#include "GraphicsStructures/SpeedTreeForest.h"
extern float g_cutoffFade;

using namespace GraphicsStructures;

__forceinline SpeedTreeForest::ModelGroup** getModels(ECBase::ECDynArray<SpeedTreeForest::ModelGroup*>& a) { if (a.size()) return &*a.begin(); return 0; }

// FUNCTION: 0x005333D0
void GraphicsStructures::SpeedTreeForest::DrawModels(void* context)
{
    UpdateLightProbe();
    if (!(g_cutoffFade < 1.0f && unk2C == 0)) {
        unsigned int i;
        unsigned int count = modelGroups.size();
        ModelGroup** p = getModels(modelGroups);
        for (i = 0; i < count; ++i) { if (p[i]->anyVisible) DrawModelGroup(context, p[i], 4); }
        for (i = 0; i < count; ++i) { if (p[i]->anyVisible) DrawModelGroup(context, p[i], 8); }
        for (i = 0; i < count; ++i) { if (p[i]->anyVisible) DrawModelGroup(context, p[i], 2); }
        for (i = 0; i < count; ++i) { if (p[i]->anyVisible) DrawModelGroup(context, p[i], 1); }
    }
    DrawBillboards(context, true);
}