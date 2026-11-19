class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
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
};

class CResGFF {
public:
    virtual ~CResGFF();
};

class CResIFO : public CResGFF {
public:
};

class CCModule : public CGameObject, public CResIFO {
public:
    char pad0[0x168];
    int unk170;
    void RestoreStateOnAreas();
    int OnGameLoaded();
};

// FUNCTION: 0x005FE900
int CCModule::OnGameLoaded()
{
    RestoreStateOnAreas();
    unk170 = 1;
    vf64();
    return 0;
}
