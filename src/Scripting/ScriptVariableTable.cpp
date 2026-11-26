#include "ScriptVariableTable.h"
#include "Gff4/BlockRef.h"

extern unsigned int g_scriptVarTemplateSVI1;

extern unsigned int g_scriptVarTemplateSVF1;

extern unsigned int g_scriptVarTemplateSVS1;

extern unsigned int g_scriptVarTemplateSVO1;

extern unsigned int g_scriptVarTemplateSVR1;


// From src/Scripting/0x00702490_ScriptVariableTable_SaveStructHasList.cpp
// FUNCTION: 0x00702490
bool ScriptVariableTable::SaveStructHasList(void* saveStruct)
{
    return reinterpret_cast<Gff4::BlockRef*>(saveStruct)->HasField(17000);
}

// From src/Scripting/0x007024A0_ScriptVariableTable_GetSaveLabelForType.cpp
// FUNCTION: 0x007024A0
unsigned int __stdcall ScriptVariableTable::GetSaveLabelForType(unsigned char variableType)
{
    switch (variableType) {
    case 1:
        return g_scriptVarTemplateSVI1;
    case 2:
        return g_scriptVarTemplateSVF1;
    case 3:
        return g_scriptVarTemplateSVS1;
    case 4:
        return g_scriptVarTemplateSVO1;
    case 12:
        return g_scriptVarTemplateSVR1;
    default:
        return 0;
    }
}

// From src/Scripting/0x00702BC0_ScriptVariableTable_WriteValueField.cpp
// FUNCTION: 0x00702BC0
void __stdcall ScriptVariableTable::WriteValueField(void* volatile record, void* saveStruct)
{
    unsigned char* __restrict rec = (unsigned char*)record;
    switch (rec[8]) {
    case 1: {
        record = *(void**)(rec + 0xc);
        ((Gff4::BlockRef*)saveStruct)->SetInt32(0x426b, (void*)&record);
        return;
    }
    case 2:
        ((Gff4::BlockRef*)saveStruct)->SetFloat(0x426b, (float*)(rec + 0xc));
        return;
    case 4: {
        Gff4::BlockRef* save = (Gff4::BlockRef*)(void* volatile&)saveStruct;
        record = *(void**)(rec + 0xc);
        save->SetUInt32(0x426b, (void*)&record);
        return;
    }
    case 3:
    case 12:
        ((Gff4::BlockRef*)saveStruct)->SetStringById(0x426b, *(void**)(rec + 0xc));
        return;
    }
}
