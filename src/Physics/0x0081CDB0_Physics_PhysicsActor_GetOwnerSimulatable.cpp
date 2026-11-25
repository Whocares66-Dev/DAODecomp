#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatableNode.h"

// FUNCTION: 0x0081CDB0
int Physics::PhysicsActor::GetOwnerSimulatable() {
    if (!unk20 && node != 0) {
        return (int)node->GetOwnerSimulatable();
    }
    return 0;
}