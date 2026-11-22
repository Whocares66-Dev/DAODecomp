// Candidate for 0x006AAC20 CCCreature::OnDecapitateEvent.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class CAppearance {
public:
    char pad0[0x5D];
    unsigned char decapitated;
    static void UpdateHeadPartVisibility(void* appearance, void* model);
};

class CCPolyBase {
public:
    virtual ~CCPolyBase();
    char pad0[0x70 - 4];
};

class CCCreature : public CCPolyBase, public SEffectsHolder {
public:
    char pad1[0x7B0 - 0x70 - sizeof(SEffectsHolder)];
    CAppearance* appearance;
    bool OnDecapitateEvent(void* event);
};

// FUNCTION: 0x006AAC20
bool CCCreature::OnDecapitateEvent(void* event)
{
    appearance->decapitated = 1;
    CAppearance* ap = appearance;
    void* model = reinterpret_cast<void*>(GetAnimation());
    CAppearance::UpdateHeadPartVisibility(ap, model);
    return true;
}
