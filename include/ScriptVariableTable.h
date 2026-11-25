#pragma once
#include "ScriptVariableKey.h"
#include "ECBase/ECDynArray.h"

// One script variable: its key and the value (the value's layout is the script family's; 16 bytes proven by the table's
// element stride, ScriptVariableTable::FindVariable 0x00702D50).
class ScriptVariable {
public:
    ScriptVariableKey id;
    unsigned char value[8];
};

// 0xD4 bytes (CCObject +0x2E0, CCArea +0x260; constructor 0x00703D80 builds 13 arrays of 16 bytes and one more dword):
// the variables of each of the 13 types, by type index.
class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);                         // 0x00702E90
    float ForScript_GetLocalFloat(const void* key);                     // 0x00702EC0
    ECBase::ECString ForScript_GetLocalString(const void* key);         // 0x00702EF0
    void* FindVariable(ScriptVariableKey* key, unsigned char variableType);  // 0x00702D50
    ECBase::ECDynArray<ScriptVariable> byType[13];
    int unkD0;
};
