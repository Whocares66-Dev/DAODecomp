#include "Command.h"
#include "CCCombatData.h"
#include "CCCreature.h"

// The library's Commands: the CSCommandHandler's start / end handlers (no header declares the class).
class Commands {
public:
    static int __stdcall SwitchWeaponSetsStart(Command* command, CCObject* object);
};

// FUNCTION: 0x00743570
int __stdcall Commands::SwitchWeaponSetsStart(Command* command, CCObject* object)
{
    CCCreature* creature = object->GetCreature();
    if (creature != 0) {
        CDataArrays* arr = new CDataArrays();
        int v = command->data->GetInteger(0);
        arr->SetInteger(0, v);
        object->AddSubAction(0x16, (int)arr, 0, 1, 0);
        if (creature->combatData->WeaponsDrawn() == 1) {
            CDataArrays* arr2 = new CDataArrays();
            arr2->SetInteger(0, 1);
            creature->AddSubAction(0x30, (int)arr2, 0, 1, 0);
        }
        return 1;
    }
    return 0;
}
