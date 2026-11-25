#include "EC/Cutscene/Actor.h"
#include "AnimBase.h"

namespace Stub {
void NoOp(int x);  // 0x005BDCF0
}

// FUNCTION: 0x007CD160
void EC::Cutscene::Actor::ForceModelLevel(AnimBase* modelHolder)
{
    if (modelHolder != 0) {
        Stub::NoOp(9);
        modelHolder->SetUnavailableLevels(~(1u << lod) & 0xf);
        modelHolder->LodLevelFromBand(lod, 0);
        Stub::NoOp(9);
    }
}
