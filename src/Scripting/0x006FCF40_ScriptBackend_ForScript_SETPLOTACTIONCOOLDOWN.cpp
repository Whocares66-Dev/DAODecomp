namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
};
}

class CooldownAttr {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void SetFloat(float v);
    int pad[3];
};

class ArmyInfo {
public:
    int pad0[0x9c / 4];
    float cooldownTotal;
    CooldownAttr cooldownTime;
    CooldownAttr cooldownPercent;
    int evType;
    int srcId;
    int tgtId;
    std::wstring name;
};

class ArmyControl {
public:
    void* FindArmyInfoById(unsigned int id);
};

class ScriptBackend {
public:
    void ForScript_SetPlotActionCooldown(unsigned int id, float cooldown, int a, int b, int c, std::wstring str);
};

// FUNCTION: 0x006FCF40
void ScriptBackend::ForScript_SetPlotActionCooldown(unsigned int id, float cooldown, int a, int b, int c, std::wstring str)
{
    ArmyInfo* info = (ArmyInfo*)((ArmyControl*)this)->FindArmyInfoById(id);
    float zero = 0.0f;
    if (info != 0 && cooldown >= zero) {
        info->cooldownTotal = cooldown;
        info->cooldownTime.SetFloat(cooldown);
        info->cooldownPercent.SetFloat(1.0f);
        info->evType = a;
        info->srcId = b;
        info->tgtId = c;
        info->name = str;
    }
}
