// Candidate for 0x007A4F90 CSSubActionHandler::SetWeaponState.

namespace NameRegistry {
class Entry40 {
public:
    ~Entry40();
};
}

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetInteger(int index, int value);
};

class CCCombatData {
public:
    static int s_weaponSetNone;
    unsigned char WeaponsDrawn();
    int *GetVectorCopy_0x1C(void *out);
};

class CCObject {
public:
    bool HasAnimation(int id);
    void PlayOverlayAnimation(int animId, unsigned char force, float blend);
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class CCCreature : public CCObject {
public:
    int pad0[0x2CA];
    unsigned char pad_b28;
    unsigned char flagB29;
    unsigned char pad_b2a;
    unsigned char pad_b2b;
    int pad1[0x4D];
    CCCombatData *combat;
    bool IsInCombat();
    void SetCombatTrees(int v);
};

class CSSubActionHandler {
public:
    static void __stdcall SetWeaponState(void *creature, int mode, unsigned char overlay);
};

// FUNCTION: 0x007A4F90
void __stdcall CSSubActionHandler::SetWeaponState(void *creatureP, int mode, unsigned char overlay)
{
    if (mode == 0) return;
    bool bVar5 = true;
    if (mode == 2) bVar5 = false;
    CCCreature *creature = (CCCreature *)creatureP;
    int local48[15];
    unsigned char drawn = creature->combat->WeaponsDrawn();
    if (drawn != bVar5) {
        if (overlay != 0) {
            int id = 0x6c;
            if (!bVar5) id = 0x6d;
            if (creature->HasAnimation(id)) {
                creature->PlayOverlayAnimation(id, 0, 3.0f);
            } else {
                creature->SetCombatTrees(bVar5);
            }
            if (creature->IsInCombat() || !bVar5) return;
            creature->SetCombatTrees(1);
            return;
        } else {
            int v = 1;
            if (!bVar5) v = 0;
            CDataArrays *pCVar3 = new CDataArrays();
            pCVar3->SetInteger(0, v);
            creature->AddSubAction(0x30, (int)pCVar3, 1, 1, 0);
            return;
        }
    }
    if (creature->flagB29 == bVar5) return;
    int *piVar4 = creature->combat->GetVectorCopy_0x1C(local48);
    bool bVar2 = *piVar4 == CCCombatData::s_weaponSetNone;
    ((NameRegistry::Entry40 *)local48)->~Entry40();
    if (!bVar2) return;
    creature->SetCombatTrees(bVar5);
}
