#include "ScriptVariableTable.h"

// FUNCTION: 0x00703BF0
ScriptVariable* ScriptVariableTable::FindOrCreateVariable(void* name, int type, int create)
{
    ScriptVariable* found = FindVariable((ScriptVariableKey*)name, (unsigned char)type);
    if (found == 0 && (char)create != 0) {
        return CreateVariable(name, (unsigned char)type);
    }
    return found;
}
