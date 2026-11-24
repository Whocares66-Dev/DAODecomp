// Candidate for 0x00699F30 CCObject::PlayAnimation.

#include "SmartData/Attribute.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
// SmartObject occupies +0x18 through +0x6F in the CCObject constructors.
namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad0[0x54 / 4];
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    void PlayAnimation(unsigned int animId);
};

// FUNCTION: 0x00699F30
void CCObject::PlayAnimation(unsigned int animId)
{
    Play(animId, 1.0f, -2.0f, 1);
}


