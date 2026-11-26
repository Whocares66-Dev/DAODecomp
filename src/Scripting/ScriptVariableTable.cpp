#include "ScriptVariableTable.h"
#include "Gff4/BlockRef.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include <vector>
#include "Gff4/Template.h"

extern unsigned int g_scriptVarTemplateSVI1;

extern unsigned int g_scriptVarTemplateSVF1;

extern unsigned int g_scriptVarTemplateSVS1;

extern unsigned int g_scriptVarTemplateSVO1;

extern unsigned int g_scriptVarTemplateSVR1;

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

// From src/Scripting/ScriptVariableTable.cpp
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

// From src/Scripting/0x007048D0_ScriptVariableTable_DefineSaveStruct.cpp
// FUNCTION: 0x007048D0
void ScriptVariableTable::DefineSaveStruct(void* builder, void* registry)
{
    Gff4::Template svi(0x31495653);
    AddFieldInline(svi, 0x4269, 0xe);
    AddFieldInline(svi, 0x426b, 5);
    g_scriptVarTemplateSVI1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svi);

    Gff4::Template svf(0x31465653);
    AddFieldInline(svf, 0x4269, 0xe);
    AddFieldInline(svf, 0x426b, 8);
    g_scriptVarTemplateSVF1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svf);

    Gff4::Template svs(0x31535653);
    AddFieldInline(svs, 0x4269, 0xe);
    AddFieldInline(svs, 0x426b, 0xe);
    g_scriptVarTemplateSVS1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svs);

    Gff4::Template svo(0x314f5653);
    AddFieldInline(svo, 0x4269, 0xe);
    AddFieldInline(svo, 0x426b, 4);
    g_scriptVarTemplateSVO1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svo);

    Gff4::Template svr(0x31525653);
    AddFieldInline(svr, 0x4269, 0xe);
    AddFieldInline(svr, 0x426b, 0xe);
    g_scriptVarTemplateSVR1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svr);

    AddFieldInline(*(Gff4::Template*)builder, 0x4268, 0xa000ffff);
}

// From src/Scripting/0x00702510_ScriptVariableTable_GetTypeForSaveLabel.cpp
// FUNCTION: 0x00702510
unsigned char __stdcall ScriptVariableTable::GetTypeForSaveLabel(unsigned int label)
{
    if (label == 0x31495653) {
        return 1;
    }
    if (label == 0x31465653) {
        return 2;
    }
    if (label == 0x31535653) {
        return 3;
    }
    if (label == 0x314f5653) {
        return 4;
    }
    char c = (char)(label != 0x31525653);
    c = c - 1;
    return (unsigned char)(c & 0xc);
}

// From src/Scripting/0x00703BF0_ScriptVariableTable_FindOrCreateVariable.cpp
// FUNCTION: 0x00703BF0
ScriptVariable* ScriptVariableTable::FindOrCreateVariable(void* name, int type, int create)
{
    ScriptVariable* found = FindVariable((ScriptVariableKey*)name, (unsigned char)type);
    if (found == 0 && (char)create != 0) {
        return CreateVariable(name, (unsigned char)type);
    }
    return found;
}
