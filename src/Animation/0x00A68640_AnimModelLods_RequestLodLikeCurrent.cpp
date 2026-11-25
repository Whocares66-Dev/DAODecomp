#include "AnimModelLods.h"
#include "Physics/ISimulatable.h"

// FUNCTION: 0x00A68640
void AnimModelLods::RequestLodLikeCurrent(int lod, int reason)
{
    if (lod != -1) {
        int a = (int)currentModel->slot02();
        int iVar1 = currentModel->AsSimulatable() != 0 ? currentModel->AsSimulatable()->GetColumnCount() : 0;
        int b = currentModel->slot15();
        int c = -1;
        if (currentModel->AsSimulatable() != 0) {
            Physics::ISimulatable* p = currentModel->AsSimulatable();
            c = p->vf20();
        }
        RequestLodModel(lod, reason, a, b, c, iVar1);
    }
}
