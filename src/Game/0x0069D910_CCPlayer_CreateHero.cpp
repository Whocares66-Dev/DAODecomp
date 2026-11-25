// Candidate for 0x0069D910 CCPlayer::CreateHero.

#include <string>
#include "CResRef.h"
#include "Gff4/BlockRef.h"
#include "CCCreature.h"
#include "CCPlayer.h"


#pragma pack(push, 1)

#pragma pack(pop)





// FUNCTION: 0x0069D910
CCCreature* CCPlayer::CreateHero(unsigned int arg, Gff4::BlockRef* record, int arg3)
{
    CResRef tmpl;
    CCCreature* hero = 0;
    tmpl.FromWideCString((unsigned short*)L"default_player");
    if (record->block != 0) {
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
