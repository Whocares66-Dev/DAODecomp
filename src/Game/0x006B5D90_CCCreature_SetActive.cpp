// Candidate for 0x006B5D90 CCCreature::SetActive. Check: python tools/daocheck.py <this file>

#include "MovementPath.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class SyncAlign {
public:
    void SetRate(float rate);
    void StopPartnerRate();
    int pad[4];
};

class CreaturePoolRef {
public:
    void* pool;
    void SetAvailable(unsigned char available);
};

class CAppearance {
public:
    char pad0[0x5D];
    unsigned char decapitated;
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};



class CCObject {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual int GetArea();
    virtual void vf29(); virtual void vf2A(); virtual void vf2B(); virtual void vf2C();
    virtual void vf2D(); virtual void vf2E(); virtual void vf2F(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38();
    virtual void vf39(); virtual void vf3A(); virtual void vf3B(); virtual void vf3C();
    virtual void vf3D(); virtual void vf3E(); virtual void vf3F(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf4A(); virtual void vf4B(); virtual void vf4C();
    virtual void vf4D(); virtual void vf4E(); virtual void vf4F();
    virtual void SetActive(bool active);
    void SetActive_base(bool active);
};

class GameMode {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual bool ReturnFalse();
};

class GameModeHolder {
public:
    char pad0[0x74];
    GameMode* currentMode;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeHolder* modeHolder;
};

extern CClientExoApp* g_clientExoApp;

class CCCreature : public CCObject {
public:
    SmartData::Attribute idAttr;   // 0x004
    char pad0[0x120 - 0x14];
    int position[4];               // 0x120
    char pad1[0x2C5 - 0x130];
    unsigned char active;          // 0x2C5
    char pad2[0x421 - 0x2C6];
    unsigned char deactivationPending;  // 0x421
    char pad3[0x744 - 0x422];
    SyncAlign syncAlign;           // 0x744
    char pad4[0x7B0 - 0x754];
    CAppearance* appearance;       // 0x7B0
    char pad5[0xA0C - 0x7B4];
    int selectionVfxRow;           // 0xA0C
    char pad6[0xB60 - 0xA10];
    CreaturePoolRef creaturePoolRef;  // 0xB60

    virtual void SetActive(bool on);
    CCParty* GetParty();
    MovementPath* Movement();
    void PlaceObstacle();
    void SetSelectionVfx(int row, bool on);
    int RefreshTriggerMembership(void* oldPos, void* newPos);
    void CreatePhysicsController(float a, float b);
    void DestroyPhysicsController();
};

__declspec(noinline) MovementPath* CCCreature::Movement() { return 0; }

// FUNCTION: 0x006B5D90
void CCCreature::SetActive(bool on)
{
    if (!on) {
        if (GetParty() != 0) {
            if (GetParty()->IsInParty(idAttr.Get())) {
                deactivationPending = 0;
                return;
            }
        }
    } else {
        if (active != 0 && deactivationPending != 0) {
            deactivationPending = 0;
            return;
        }
    }

    bool changed = (active != on);
    CCObject::SetActive(on);

    syncAlign.SetRate(0.0f);
    syncAlign.StopPartnerRate();

    MovementPath* mp = Movement();
    if (mp != 0) {
        if (on) {
            PlaceObstacle();
        } else {
            mp->LiftObstacle();
        }
    }

    if ((g_clientExoApp == 0 || g_clientExoApp->modeHolder->currentMode->ReturnFalse()) && on) {
        SetSelectionVfx(selectionVfxRow, true);
    } else {
        SetSelectionVfx(0, false);
    }

    if (GetArea() != 0) {
        RefreshTriggerMembership(position, position);
    }

    if (creaturePoolRef.pool != 0 && !on && appearance->decapitated == 0) {
        creaturePoolRef.SetAvailable(1);
    }

    if (changed) {
        if (on) {
            CreatePhysicsController(-1.0f, -1.0f);
        } else {
            DestroyPhysicsController();
        }
    }
}
