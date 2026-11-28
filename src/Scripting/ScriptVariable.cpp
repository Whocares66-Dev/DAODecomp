#include "ScriptVariableTable.h"
#include "CScriptLocation.h"
#include "CScriptEvent.h"
#include "CGameEffect.h"
#include "Command.h"
#include "ECMemory/ECMemory.h"

// FUNCTION: 0x007026C0
void __cdecl ScriptVariable::FreeValue(ScriptVariable *record)
{
    switch (record->type)
    {
    case 5: {
        CScriptLocation *location = static_cast<CScriptLocation *>(record->value);
        if (location != 0)
        {
            location->~CScriptLocation();
            ECMemory::Free(location);
            return;
        }
        break;
    }
    case 9: {
        Command *command = static_cast<Command *>(record->value);
        if (command != 0)
        {
            command->FreeData();
            ECMemory::Free(command);
            return;
        }
        break;
    }
    case 8: {
        CScriptEvent *event = static_cast<CScriptEvent *>(record->value);
        if (event != 0)
        {
            delete event;
            return;
        }
        break;
    }
    case 10:
    case 11: {
        CGameEffect *effect = static_cast<CGameEffect *>(record->value);
        if (effect != 0)
        {
            delete effect;
            return;
        }
        break;
    }
    case 3:
    case 12: {
        ECBase::ECString *text = static_cast<ECBase::ECString *>(record->value);
        if (text != 0)
        {
            text->~ECString();
            ECMemory::Free(text);
        }
        break;
    }
    case 4:
    case 6:
    case 7:
        break;
    default:
        return;
    }
}
