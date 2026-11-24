// Candidate for 0x00536010 SpeedTree::UpdateGroupLods.
#include <xmmintrin.h>
#include <math.h>
#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)

template<> void std::vector<unsigned int>::push_back(const unsigned int&);

void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible) { flags |= 2; return; }
    flags &= 0xfffffffd;
}
bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return (flags & 1) != 0;
}

class SpeedTree {
public:
    static void __stdcall UpdateGroupLods(void* batch);
    static float s_lodFactorSquared;
    static float s_lodNearDistanceSq;
    static float s_lodFarDistanceSq;
};

extern char g_captureMovie;
extern __m128 g_speedTreeCameraPosition;
void __cdecl _invalid_parameter_noinfo();

struct __declspec(align(16)) V4 {
    float x, y, z, w;
};

#define TREE_MAX(a,b) ((a) > (b) ? (a) : (b))
#define TREE_MIN(a,b) ((a) < (b) ? (a) : (b))
#define Clamp(v,lo,hi) TREE_MIN(TREE_MAX(v,lo),hi)

// FUNCTION: 0x00536010
void __stdcall SpeedTree::UpdateGroupLods(void* p)
{
    GraphicsStructures::SpeedTreeForest::ModelGroup* batch = (GraphicsStructures::SpeedTreeForest::ModelGroup*)p;
    unsigned int count = (batch->instances).size();
    GraphicsStructures::SpeedTreeInstance* const* data = batch->instances.GetData();
    (batch->thirdList).Clear(false);
    (batch->pendingInstances).Clear(false);
    batch->anyVisible = 1;
    float factor = SpeedTree::s_lodFactorSquared;
    char cap = g_captureMovie;
    unsigned int i = 0;
    if (count > 0) {
        do {
            GraphicsStructures::SpeedTreeInstance* inst = data[i];
            unsigned int instId = (unsigned int)inst;
            inst->SetVisible(true);
            if (inst->IsActive()) {
                float nearD, farD;
                if (cap == 0) {
                    nearD = inst->nearDistanceSquared * factor;
                    farD = inst->farDistanceSquared * factor;
                } else {
                    nearD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodNearDistanceSq;
                    farD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodFarDistanceSq;
                }
                V4 diff;
                *(__m128*)&diff = _mm_sub_ps(g_speedTreeCameraPosition, inst->position.v);
                float d = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                inst->SetLod(1.0f - Clamp((d - nearD) / (farD - nearD), 0.0, 1.0));
                if (!(fabsf(inst->lod) < 0.001f)) {
                    reinterpret_cast<std::vector<unsigned int>&>(batch->pendingInstances).push_back(instId);
                }
                if (inst->drawBillboard != 0) {
                    reinterpret_cast<std::vector<unsigned int>&>(batch->thirdList).push_back(instId);
                }
            }
            ++i;
        } while (i < count);
    }
}
