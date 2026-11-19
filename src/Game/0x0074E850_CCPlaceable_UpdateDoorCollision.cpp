class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class SEffectsHolder {
public:
    virtual void vf00();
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
    virtual void SetFadeScale(float value);
};

// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable {
public:
    char pad0[0x70];
    SEffectsHolder effects;
    char pad1[0x638 - 0x74];
    unsigned char baseType;
    bool DoorBlocks();
    void SetCollisionBlocking(bool blocking);
    void UpdateDoorCollision(bool param_1);
};

// FUNCTION: 0x0074E850
void CCPlaceable::UpdateDoorCollision(bool param_1)
{
    static float s_doorOpenModelValue;
    if (baseType == 1) {
        bool blocks = DoorBlocks();
        SetCollisionBlocking(blocks);
        int mode = g_clientExoApp->GetGameMode();
        if (!blocks && (param_1 || (mode != 4 && mode != 5))) {
            effects.SetFadeScale(s_doorOpenModelValue);
            return;
        }
        effects.SetFadeScale(1.0f);
    }
}
