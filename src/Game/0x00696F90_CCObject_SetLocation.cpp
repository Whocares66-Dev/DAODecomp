namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int pad[0x1b];
};
}

class CCArea;

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void ApplyAllEffects(unsigned char param_1);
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual unsigned char IsActive();
};

class CCObject {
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
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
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
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void SetLocation(CCArea* area, void* position, int flag);
    virtual void RemoveFromArea();
    virtual void vf100();
    virtual void AddToScene(void* scene);
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void UpdateAILevel();

    CCArea* Area();
    void SetPosition(void* position, bool force);

    SmartData::Attribute attr4;
    SEffectsHolder seh70;
    int pad1[(0x1AC - 0x74) / 4];
    unsigned char visible;
    char pad2[0x254 - 0x1AD];
    unsigned int areaId;
    int pad3[(0x3C4 - 0x258) / 4];
    int teamId;
};

class CCArea {
public:
    int pad0;
    SmartData::Attribute attr4;
    int pad1[(0x62C - 0x70) / 4];
    void* field62c;
    void AddObject(void* obj, int flag);
    void AddObjectToTeam(void* object, int team);
};

// FUNCTION: 0x00696F90
void CCObject::SetLocation(CCArea* area, void* position, int flag)
{
    CCArea* cur = Area();
    int removed = 0;
    if (cur == 0 || cur != area || flag == 1) {
        removed = 1;
        RemoveFromArea();
    }
    if (area != 0) {
        SetPosition(position, true);
        if (removed == 1) {
            areaId = area->attr4.Get();
            if (flag == removed)
                area->AddObject((void*)attr4.Get(), 0);
            else
                area->AddObject((void*)attr4.Get(), 1);
            if (seh70.IsActive() && visible != 0)
                AddToScene(area->field62c);
        }
        area->AddObjectToTeam(this, teamId);
        UpdateAILevel();
        seh70.ApplyAllEffects(0);
    }
}
