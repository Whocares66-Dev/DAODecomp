// Candidate for 0x007E8700 CProjectile::Start.

namespace SmartData {
struct Attribute {
    unsigned int Get();
};
}

class CClientExoApp {
public:
    void* GetControlledCreatureArea();
};

class CRules {
public:
    bool GetBool(int table, unsigned int row, unsigned int column, unsigned char* out);
};

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

class AnimChild {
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
    virtual void vfA0(int v);
};

class AnimHolder {
public:
    int pad0;
    AnimChild* child;
};

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(float f, int i);
    char pad0[0x18 - 4];
    AnimHolder* holder;
};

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
};

class CProjectile : public CGameObject {
public:
    void Start(void* area);
    bool AddModelToArea(void* area);
    int AttachToHoldNode();
    void SetWeaponTrailsActive(bool active);

private:
    char pad0[0x154 - 4];
    AnimBase* animBase;
    char pad1[0x254 - 0x158];
    unsigned int areaId;
    char pad2[0x444 - 0x258];
    int life;
    char pad3[0x4a4 - 0x448];
    int projectileRow;
};

// FUNCTION: 0x007E8700
void CProjectile::Start(void* area)
{
    if (area != 0) {
        areaId = ((SmartData::Attribute*)((char*)area + 4))->Get();
    } else {
        void* pvVar2 = g_clientExoApp->GetControlledCreatureArea();
        if (pvVar2 != 0) {
            areaId = ((SmartData::Attribute*)((char*)pvVar2 + 4))->Get();
        }
    }
    AddModelToArea(area);
    life = 1;
    unsigned char flag = 0;
    g_rules->GetBool(4, projectileRow, 0x6484b80, &flag);
    if (flag) {
        animBase->vf20(0.0f, 0);
        AnimChild* c = animBase->holder->child;
        if (c != 0) {
            c->vfA0(1);
        }
    }
    SetWeaponTrailsActive(false);
    AttachToHoldNode();
    this->vf64();
}
