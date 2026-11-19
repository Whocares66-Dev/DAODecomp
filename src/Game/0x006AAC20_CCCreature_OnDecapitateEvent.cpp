// Candidate for 0x006AAC20 CCCreature::OnDecapitateEvent.

class CAppearance {
public:
    char pad0[0x5D];
    unsigned char decapitated;
    static void UpdateHeadPartVisibility(void* appearance, void* model);
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void* GetAnimation();
};

class CCPolyBase {
public:
    virtual ~CCPolyBase();
    char pad0[0x70 - 4];
};

class CCCreature : public CCPolyBase, public SEffectsHolder {
public:
    char pad1[0x7B0 - 0x70 - 4];
    CAppearance* appearance;
    bool OnDecapitateEvent(void* event);
};

// FUNCTION: 0x006AAC20
bool CCCreature::OnDecapitateEvent(void* event)
{
    appearance->decapitated = 1;
    CAppearance* ap = appearance;
    void* model = GetAnimation();
    CAppearance::UpdateHeadPartVisibility(ap, model);
    return true;
}
