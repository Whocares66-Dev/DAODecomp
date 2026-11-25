#include "CameraRig.h"
#include "CameraRigBehaviour.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x006C2A90
CameraRigBehaviour* CameraRig::FindBehaviour(int kind, int key)
{
    for (unsigned int i = 0; i < behaviours.InlineSize(); ++i) {
        if (behaviours[i]->key == key && behaviours[i]->kind == kind)
            return behaviours[i];
    }
    return 0;
}
