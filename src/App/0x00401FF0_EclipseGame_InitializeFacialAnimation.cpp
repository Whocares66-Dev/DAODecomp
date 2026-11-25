namespace FacialAnimation {
class FacialAnimationManager {
public:
    static FacialAnimationManager* Get();
    virtual void unk0();
    virtual void unk4();
    virtual bool unk8();
};
}

#include "EclipseGame.h"


// FUNCTION: 0x00401FF0
bool EclipseGame::InitializeFacialAnimation()
{
    return FacialAnimation::FacialAnimationManager::Get()->unk8();
}
