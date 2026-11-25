#include "CameraRig.h"
#include "CameraRigBehaviour.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x006C29F0
bool CameraRig::HasBehaviour(int kind, int key)
{
    for (unsigned int i = 0; i < behaviours.InlineSize(); ++i) {
        if (behaviours[i]->key == key && behaviours[i]->kind == kind)
            return true;
    }
    return false;
}
