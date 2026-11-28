#include "CSSubActionHandler.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "AnimBase.h"

enum WeaponAnimation
{
    Draw = 100,
    Sheathe = 101,
    DrawOverlay = 108,
    SheatheOverlay = 109,
    DrawFallback = 110,
    SheatheFallback = 111,
    CombatDraw = 177,
    CombatSheathe = 178
};

// FUNCTION: 0x007A26E0
int CSSubActionHandler::DrawOrSheathe(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature)
    {
        bool skipInCombat = subAction->data->GetFlag(0) == 1;
        if (skipInCombat && creature->IsInCombat() == true)
            return 1;

        int requestedAnimation;
        switch (subAction->data->GetInteger(0))
        {
        case 0:
            requestedAnimation = Sheathe;
            break;
        case 1:
            requestedAnimation = Draw;
            break;
        default:
            requestedAnimation = creature->combatData->WeaponsDrawn() ? Sheathe : Draw;
        }

        unsigned char drawn = creature->combatData->WeaponsDrawn();
        bool drawing;
        if (creature->GetAnimation()->GetWeightById(DrawOverlay, 0) > 0.0f)
            drawing = true;
        else
            static_cast<volatile bool &>(drawing) = false;
        bool sheathing = creature->GetAnimation()->GetWeightById(SheatheOverlay, 0) > 0.0f;

        if (requestedAnimation == Draw)
        {
            if (drawn || drawing)
                return 1;
        }
        else if (requestedAnimation == Sheathe)
        {
            if (!drawn || sheathing)
                return 1;
        }
        else
        {
            return 1;
        }

        int animation = requestedAnimation;
        CDataArrays *data = 0;
        const int &combatState = creature->combatData->combatState;
        if (combatState)
        {
            if (requestedAnimation == Draw)
                animation = CombatDraw;
            else if (requestedAnimation == Sheathe)
                animation = CombatSheathe;
        }

        if (creature->HasAnimation(animation))
        {
            data = new CDataArrays;
            data->SetInteger(0, animation);
            data->SetFlag(3, 1);
            creature->AddSubAction(0x25, (int)data, 1, 1, 0);

            data = new CDataArrays;
            data->SetFlag(0, 1);
            owner->AddSubAction(5, (int)data, 0, 1, 0);
        }
        else
        {
            CCCombatData *combatData = creature->combatData;
            bool draw = !drawn;
            combatData->SetWeaponsDrawn(draw, 0);

            int fallback = 0;
            if (animation == Draw)
                fallback = DrawFallback;
            else if (animation == Sheathe)
                fallback = SheatheFallback;

            if (creature->HasAnimation(fallback))
            {
                data = new CDataArrays;
                data->SetInteger(0, fallback);
                data->SetFlag(3, 1);
                creature->AddSubAction(0x25, (int)data, 1, 1, 0);
            }
            else
            {
                creature->SetCombatTrees(draw);
            }
        }
    }
    return 1;
}
