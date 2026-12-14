#pragma once

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ScriptVariableKey.h"
#include "CScriptEvent.h"

class CScriptLocation;
class CGameEffect;
class Command;
class ScriptVariableNames;
class CResGFF;
namespace Gff4
{
class BlockRef;
class RootedFile;
class StructReader;
class Template;
} // namespace Gff4

// One local variable of a script variable table: 0x14 bytes, the element of the
// table's per-type arrays (ScriptVarTable::CreateVariable 0x00703A00 builds
// {key, type, value, 0}; FindVariable 0x00702D50 steps by 0x14). The value is
// the heap object the type names (3 ECString, 5 CScriptLocation, 8
// CScriptEvent, 9 Command, 10/11 CGameEffect, 12 ResourceName; the others are
// stored inline in the union).
class ScriptVariable
{
  public:
    static void __cdecl FreeValue(ScriptVariable *record); // 0x007026C0

    ScriptVariableKey id; // +0x0 (table, mode)
    unsigned char type;   // +0x8
    union {
        int intValue;
        unsigned int uintValue;
        float floatValue;
        ECBase::ECString *stringValue;
        CScriptEvent::ResourceName *resourceValue;
        CScriptLocation *locationValue;
        CScriptEvent *eventValue;
        Command *commandValue;
        CGameEffect *effectValue;
    }; // +0xC
    bool flag; // +0x10
};

// A table of script variables, one array per variable type (13 types; CCArea
// +0x260, CCModule, CCObject...).
class ScriptVariableTable
{
  public:
    ScriptVariableTable();                                                             // 0x00703D80
    ~ScriptVariableTable();                                                            // 0x00703480
    ScriptVariable *CreateVariable(const ScriptVariableKey *name, unsigned char type); // 0x00703A00
    void CopyFrom(ScriptVariableTable *source);                                        // 0x00705760
    ScriptVariable *FindVariable(const ScriptVariableKey *key,
                                 unsigned char variableType); // 0x00702D50
    ScriptVariable *FindOrCreateVariable(const ScriptVariableKey *name, int type,
                                         int create);                                               // 0x00703BF0
    int ForScript_GetLocalInt(const ScriptVariableKey *key);                                        // 0x00702E90
    float ForScript_GetLocalFloat(const ScriptVariableKey *key);                                    // 0x00702EC0
    ECBase::ECString ForScript_GetLocalString(const ScriptVariableKey *key);                        // 0x00702EF0
    int ForScript_GetLocalObject(const ScriptVariableKey *key);                                     // 0x00702FB0
    CScriptLocation *ForScript_GetLocalLocation(const ScriptVariableKey *key);                      // 0x00702FE0
    unsigned int ForScript_GetLocalPlayer(const ScriptVariableKey *key);                            // 0x007030A0
    CScriptEvent *ForScript_GetLocalEvent(const ScriptVariableKey *key);                            // 0x007030C0
    Command *ForScript_GetLocalCommand(const ScriptVariableKey *key);                               // 0x00703170
    CGameEffect *ForScript_GetLocalEffect(const ScriptVariableKey *key);                            // 0x00703210
    CGameEffect *ForScript_GetLocalItemProperty(const ScriptVariableKey *key);                      // 0x007032C0
    CScriptEvent::ResourceName ForScript_GetLocalResource(const ScriptVariableKey *key);            // 0x00703370
    void ForScript_SetLocalInt(const ScriptVariableKey *key, int value, int create, bool flag);     // 0x00703DB0
    void ForScript_SetLocalFloat(const ScriptVariableKey *key, float value, int create, bool flag); // 0x00703DF0
    void ForScript_SetLocalString(const ScriptVariableKey *key, ECBase::ECString *value, int create,
                                  bool flag);                                                      // 0x00703E30
    void ForScript_SetLocalObject(const ScriptVariableKey *key, int value, int create, bool flag); // 0x00703E70
    void ForScript_SetLocalLocation(const ScriptVariableKey *key, CScriptLocation *value, int create,
                                    bool flag); // 0x00703EB0
    void ForScript_SetLocalPlayer(const ScriptVariableKey *key, unsigned int value, int create,
                                  bool flag); // 0x00703F50
    void ForScript_SetLocalEvent(const ScriptVariableKey *key, CScriptEvent *value, int create,
                                 bool flag);                                                             // 0x00703F80
    void ForScript_SetLocalCommand(const ScriptVariableKey *key, Command *value, int create, bool flag); // 0x00704020
    void ForScript_SetLocalEffect(const ScriptVariableKey *key, CGameEffect *value, int create,
                                  bool flag); // 0x007040C0
    void ForScript_SetLocalItemProperty(const ScriptVariableKey *key, CGameEffect *value, int create,
                                        bool flag); // 0x00704160
    void ForScript_SetLocalResource(const ScriptVariableKey *key, ECBase::ECString *value, int create,
                                    bool flag);                   // 0x00704200
    static bool SaveStructHasList(Gff4::BlockRef *saveStruct);    // 0x00702490
    unsigned int GetSaveLabelForType(unsigned char variableType); // 0x007024A0
    unsigned char GetTypeForSaveLabel(unsigned int label);        // 0x00702510
    void WriteValueField(ScriptVariable *record,
                         Gff4::BlockRef *saveStruct); // 0x00702BC0
    void AddValueField(ScriptVariable *record,
                       Gff4::BlockRef *saveStruct);                                    // 0x00702C70
    static void DefineSaveStruct(Gff4::Template *builder, Gff4::RootedFile *registry); // 0x007048D0
    void WriteToSaveFixedList(Gff4::BlockRef *saveStruct);                             // 0x00704BA0
    void ReadFromListField17000(Gff4::StructReader *r, int create,
                                bool flag); // 0x00704F60
    void ReadFromSaveFixedList(Gff4::BlockRef *save, int create,
                               bool flag);                          // 0x007053D0
    void ReadFromSave(Gff4::BlockRef *save, int create, bool flag); // 0x00705E90
    void WriteToSave(Gff4::BlockRef *saveStruct);                   // 0x00705A70
    void ReadFromGff3(CResGFF *resGff, unsigned int *structRef, int create,
                      bool flag);                  // 0x00704240
    ScriptVariableNames *GetVariableNames();       // 0x0042FA20, folded with ServiceHubImpl::GetManager6
    ECBase::ECDynArray<ScriptVariable> byType[13]; // +0x0
    ScriptVariableNames *variableNames;            // +0xD0
};
