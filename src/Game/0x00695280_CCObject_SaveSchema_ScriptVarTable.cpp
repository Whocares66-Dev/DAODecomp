#include "CCObject.h"

// FUNCTION: 0x00695280
void __cdecl CCObject::SaveSchema_ScriptVarTable(void* builder, int unused)
{
    ScriptVariableTable::DefineSaveStruct(builder, (void*)unused);
}