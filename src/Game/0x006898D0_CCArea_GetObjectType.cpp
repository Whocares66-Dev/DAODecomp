#include "CGameObject.h"  // verified class header (tools/adopt.py)


class SEffectsHolder {
public:
    virtual ~SEffectsHolder() {}
    virtual void vf04();
    virtual void vf08();
    virtual void GetDefaultEffectFlags();
    virtual void UpdateEffects();
    virtual void ApplyAllEffects();
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation();
    virtual unsigned int Get() = 0;
    virtual int GetObjectType() = 0;
};

class CResARE {
public:
    virtual ~CResARE() {}
    int pad[0x2C];
};

class CCArea : public CGameObject, public CResARE, public SEffectsHolder {
public:
    virtual int GetObjectType();
};

// FUNCTION: 0x006898D0
int CCArea::GetObjectType()
{
    return objectType;
}
