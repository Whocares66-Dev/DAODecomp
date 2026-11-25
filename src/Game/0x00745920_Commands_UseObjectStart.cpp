#include "CSCommandHandler.h"
#include "CCCreature.h"

// The library's Commands: the CSCommandHandler's start / end handlers, called on it (no header declares the class).
class Commands : public CSCommandHandler {
public:
    int UseObjectStart(Command* command, CCObject* object);
};

// FUNCTION: 0x00745920
int Commands::UseObjectStart(Command* command, CCObject* object)
{
    if (object != 0) {
        CCCreature* creature = object->GetCreature();
        if (creature != 0) {
            float f = object->PersonalSpace();
            int v = command->data->GetObject(0);
            CDataArrays* arr = new CDataArrays();
            arr->SetObject(0, v);
            arr->SetFlag(1, 1);
            arr->SetFlag(2, 1);
            arr->SetFloat(1, 0.0f);
            arr->SetFloat(0, 0.0f);
            arr->SetFloat(3, f);
            int mode = GetMovementMode(creature, command->type);
            arr->SetInteger(2, mode);
            creature->AddSubAction(4, (int)arr, 0, 0, 0);
        }
        // the original reuses the command's register for its data (ebp)
        CDataArrays* copy = new CDataArrays(*(CDataArrays*)(command = (Command*)command->data));
        object->AddSubAction(0x15, (int)copy, 0, 0, 0);
        return 1;
    }
    return 0;
}
