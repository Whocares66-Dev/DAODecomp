// Candidate for 0x00699F20 CCObject::CallAttributeVfunction15.

#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class SEffectsHolderLike {
public:
    virtual ~SEffectsHolderLike();
    virtual void s04();
    virtual void s08();
    virtual void s0C();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void CallAttributeVfunction15();
};

class CCObject : public CGameObject, public SEffectsHolderLike {
public:
    virtual void CallAttributeVfunction15();
};

// FUNCTION: 0x00699F20
void CCObject::CallAttributeVfunction15()
{
    // This entry receives the interface subobject at owner offset 0x3c.
    CGameObject* owner = reinterpret_cast<CGameObject*>(
        reinterpret_cast<char*>(this) - (0x3c - sizeof(CGameObject)));
    owner->vf38();
}
