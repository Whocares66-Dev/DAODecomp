#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

extern char DAT_00adef14[];

#include "AnimBase.h"


// FUNCTION: 0x00A5C900
void AnimBase::StopAll()
{
    StopAnimationById(previousAnimId);
    StopAnimationById(currentAnimId);
    speed = 0.0f;
    blend = 0.0f;
    currentAnimId = 0;
    previousAnimId = 0;
    nextAnimId = 1;
    currentAnimName.Assign(DAT_00adef14);
    previousRootTree.Assign(DAT_00adef14);
    currentRootTree.Assign(DAT_00adef14);
}
