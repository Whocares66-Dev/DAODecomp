#include "CCObject.h"
#include "AnimBase.h"

// FUNCTION: 0x006958F0
void CCObject::PlayOnAnimBase(unsigned int anim, float speed, float blend, float zero, void* name1, void* name2, bool rootMotion)
{
    GetAnimation()->SetCurrentAnimation(anim, speed, blend, zero, name1, name2, rootMotion);
    if (rootMotion) {
        AnimBase* b = GetAnimation();
        b->rootMotion.Init(&position, (const Vector3*)&orientation);
    }
}