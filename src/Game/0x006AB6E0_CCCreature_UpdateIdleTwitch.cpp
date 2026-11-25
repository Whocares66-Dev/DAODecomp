#include "CCCreatureStats.h"
#include "CCCombatData.h"
#include "CCParty.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
#include "ObjectTimer.h"  // verified class header (tools/adopt.py)



class LookAt {
public:
    void Disable();
};



#include "CDataArrays.h"




// FUNCTION: 0x006AB6E0
void CCCreature::UpdateIdleTwitch()
{
    if (IsInCombat() || GetPlayingAnimation() != 1)
        return;

    int command = GetCurrentCommandType();
    CDataArrays* commandData = 0;
    unsigned memberId = -1;
    if (command != 0)
        return;

    int level = aiLevel;
    if (level < 2) {
        if (!GetParty())
            return;
        if (!GetParty()->FindMemberWithinRange2D(&position.x, 2500.0f /* 0x00B0FC58 CCCreature::s_partyRangeSquared: 50 m squared */, &memberId))
            return;
    }

    int* countdown = &idleTwitchCountdown;
    int delta = objectTimer->unk8;
    *countdown -= delta;
    if (*countdown > 0)
        return;

    bool canTwitch = !stats.Get()->HasActiveBlendTreeAbility();
    if (canTwitch && !RecheckWeaponsDrawn(false, false) && !combatData->WeaponsDrawn()) {
        bool cs = movementController.combatSpeed;
        if (cs) {
            commandData = new CDataArrays();
            commandData->SetInteger(0, 0x6f);
            commandData->SetFlag(3, true);
            QueueNewCommand(0xe, (int)commandData, 0, 0, 0, 0, 0);
        }

        int animation = PickPauseTwitchAnimation();
        if (animation) {
            CDataArrays* twitch = new CDataArrays();
            twitch->SetInteger(0, animation);
            twitch->SetInteger(5, 400);
            twitch->SetInteger(2, -1);
            twitch->SetFlag(4, true);
            twitch->SetFlag(7, true);
            QueueNewCommand(0xe, (int)twitch, 0, 0, 0, 0, 0);

            LookAt* look = GetLookAt();
            if (look)
                look->Disable();
        }
    }
    ResetTwitchCountdown(0);
}
