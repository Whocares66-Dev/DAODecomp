class CCArea;

class InCampAttr {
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
    virtual void SetValue(bool v);
    unsigned char GetByte_0xC();
};

class ScriptBackend {
public:
    CCArea* GetControlledArea();
    int ForScript_GetLocalInt(const void* key);
};

class CCParty {
public:
    int pad0[0x2e0 / 4];
    InCampAttr inCamp;
    void UpdateInactivePortraits();
    void ReleaseInactivePortraits();
    void UpdatePortraitsForArea();
};

// FUNCTION: 0x00631EB0
void CCParty::UpdatePortraitsForArea()
{
    inCamp.SetValue(false);
    CCArea* area = ((ScriptBackend*)this)->GetControlledArea();
    if (area != 0) {
        ScriptBackend* sb = (ScriptBackend*)((char*)area + 0x260);
        if (sb != 0) {
            int key[2];
            key[0] = 0;
            key[1] = 5;
            inCamp.SetValue(sb->ForScript_GetLocalInt(key) != 0);
        }
    }
    if (inCamp.GetByte_0xC()) {
        UpdateInactivePortraits();
    } else {
        ReleaseInactivePortraits();
    }
}
