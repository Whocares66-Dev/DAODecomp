#include "CSCommandHandler.h"
#include "CCCreature.h"

// The library's Commands: the CSCommandHandler's start / end handlers, called on it (no header declares the class).
class Commands : public CSCommandHandler {
public:
    int MoveToPointsStart(Command* command, CCObject* object);
};

// FUNCTION: 0x007457C0
int Commands::MoveToPointsStart(Command* command, CCObject* object)
{
    CDataArrays* arr = 0;
    CCCreature* creature = object->GetCreature();
    if (creature != 0) {
        arr = new CDataArrays(*command->data);
        unsigned int t = command->type;
        int mode = GetMovementMode(creature, t);
        arr->SetInteger(2, mode);
        creature->AddSubAction(0x34, (int)arr, 0, 0, 0);
    }
    return 1;
}
