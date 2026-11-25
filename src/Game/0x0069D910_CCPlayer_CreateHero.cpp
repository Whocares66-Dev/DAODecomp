// Candidate for 0x0069D910 CCPlayer::CreateHero.
#include "CResRef.h"


namespace Gff4 {
class BlockRef {
public:
    int unk0;
    ECBase::ECString GetStringById(unsigned int id, void* defaultValue);
};
}

class CCCreature {
public:
    CCCreature(unsigned int objectId, int a, int b);
    virtual ~CCCreature();
    void SetIsPlayerCharacter(unsigned char isPlayerCharacter);
    char pad0[0xbd8];
    int unkBDC;
    char pad1[0x140];
};

class CCPlayer {
public:
    char pad0[0x60];
    int playerId;
    void SetControlled(void* creature);
    unsigned int LoadCreatureFromTemplate(const CResRef* templateName, CCCreature* creature, Gff4::BlockRef* gffStruct, int flag);
    CCCreature* CreateHero(unsigned int arg, Gff4::BlockRef* record, int arg3);
};

// FUNCTION: 0x0069D910
CCCreature* CCPlayer::CreateHero(unsigned int arg, Gff4::BlockRef* record, int arg3)
{
    CResRef tmpl;
    CCCreature* hero = 0;
    tmpl.FromWideCString((unsigned short*)L"default_player");
    if (record->unk0 != 0) {
        int fc;
        
        fc = 0;
        tmpl.CopyLowered(CResRef(record->GetStringById(3, &fc)));
    }
    hero = new CCCreature(arg, 1, 1);
    hero->unkBDC = playerId;
    hero->SetIsPlayerCharacter(1);
    if (LoadCreatureFromTemplate(&tmpl, hero, record, arg3) != 0) {
        SetControlled(0);
        delete hero;
        return 0;
    }
    return hero;
}
