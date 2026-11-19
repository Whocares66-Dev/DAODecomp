namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0;
};
}

class CCPlayer {
public:
    unsigned int GetControlledCreatureAreaId();
};

class AIMaster {
public:
    void ForScript_SetAILevel(void* obj, int level);
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x1ac - 0xd4];
    AIMaster* aiMaster;
    int GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class EffectsHolderStub {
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
    virtual unsigned char IsActive();
};

class CCObject {
public:
    virtual void vf00();
    SmartData::Attribute attr;      // +0x4
    char pad0[0x70 - 8];
    EffectsHolderStub holder;       // +0x70
    char pad1[0x254 - 0x70 - 4];
    int areaId;                     // +0x254
    int ForScript_IsDead();
};

class CCPlaceable : public CCObject {
public:
    void UpdateAILevel();
};

// FUNCTION: 0x0074D840
void CCPlaceable::UpdateAILevel()
{
    int level = -1;
    unsigned int id = attr.Get();
    if (g_clientExoApp->GetPlaceableById(id) == (int)this) {
        if (holder.IsActive()) {
            level = 0;
            if (ForScript_IsDead() == 0) {
                CCPlayer* player = g_clientExoApp->player;
                if (player != 0) {
                    int myArea = areaId;
                    if ((int)player->GetControlledCreatureAreaId() == myArea)
                        level = 1;
                }
            }
        }
    }
    g_clientExoApp->aiMaster->ForScript_SetAILevel(this, level);
}
