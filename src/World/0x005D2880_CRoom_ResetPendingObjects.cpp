#include "CRoom.h"
#include "EC/ModelPlacementArray.h"

// FUNCTION: 0x005D2880
unsigned int CRoom::ResetPendingObjects()
{
    EC::ModelPlacementArray* mpa = reinterpret_cast<EC::ModelPlacementArray*>(GetModelPlacements());
    unsigned int n = mpa->count;
    pendingObjects.Clear(false);
    pendingObjects.ReserveIfAboveSize(n);
    for (unsigned int i = 0; i < n; ++i) {
        pendingObjects.push_back(0);
    }
    modelHandles = reinterpret_cast<int*>(pendingObjects.Begin());
    return n;
}
