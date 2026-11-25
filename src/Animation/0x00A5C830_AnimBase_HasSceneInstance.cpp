// Candidate for 0x00A5C830 AnimBase::HasSceneInstance. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "AnimBase.h"


// FUNCTION: 0x00A5C830
bool AnimBase::HasSceneInstance()
{
    return sceneInstance != 0;
}
