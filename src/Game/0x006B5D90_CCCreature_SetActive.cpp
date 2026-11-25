// Candidate for 0x006B5D90 CCCreature::SetActive. Check: python tools/daocheck.py <this file>

// These two verified headers have distinct legacy Vector3 declarations.
#include "CCCreature.h"
#include "MovementPath.h"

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

__declspec(noinline) MovementPath* CCCreature::Movement() { return 0; }

// FUNCTION: 0x006B5D90
void CCCreature::SetActive(unsigned char on)
{
    if (!on) {
        if (GetParty() != 0) {
            if (GetParty()->IsInParty(CGameObject_data.Get())) {
                reinterpret_cast<unsigned char*>(this)[0x421] = 0;
                return;
            }
        }
    } else {
        if (reinterpret_cast<unsigned char*>(this)[0x2C5] != 0 && reinterpret_cast<unsigned char*>(this)[0x421] != 0) {
            reinterpret_cast<unsigned char*>(this)[0x421] = 0;
            return;
        }
    }

    bool changed = (reinterpret_cast<unsigned char*>(this)[0x2C5] != on);
    reinterpret_cast<CCObject*>(this)->CCObject::SetActive(on);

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
        SetSelectionVfx(*reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0xA0C), true);
    } else {
        SetSelectionVfx(0, false);
    }

    if (reinterpret_cast<CCObject*>(this)->GetArea() != 0) {
        RefreshTriggerMembership(&position, &position);
    }

    if (reinterpret_cast<CreaturePoolRef*>(reinterpret_cast<char*>(this) + 0xB60)->pool != 0 && !on && reinterpret_cast<CAppearance*>(creatureAppearance)->decapitated == 0) {
        reinterpret_cast<CreaturePoolRef*>(reinterpret_cast<char*>(this) + 0xB60)->SetAvailable(1);
    }

    if (changed) {
        if (on) {
            CreatePhysicsController(-1.0f, -1.0f);
        } else {
            DestroyPhysicsController();
        }
    }
}
