#pragma once
#include "Gff4/BlockRef.h"
// Keep RootedFile's vector layout helper separate from the standard vector
// used by the save-template helpers.
#pragma push_macro("vector")
#include "Gff4/RootedFile.h"
#pragma pop_macro("vector")

#include <string.h>

namespace Gff4
{
// Some includers rename this pointer type after loading the registry header.
class RootedFile;
} // namespace Gff4

class CScriptEvent;
class CVirtualMachineScript;

typedef unsigned int ObjectId;

class CAIEvent
{
  public:
    virtual ~CAIEvent(); // slot 0, 0x0079BDD0
    CAIEvent();
    unsigned int GetSaveStructType();
    static unsigned int s_saveTemplateBase;
    static unsigned int s_saveTemplateScript;
    void WriteBaseToSave(Gff4::BlockRef *saveStruct);
    void WriteToSaveWithData(void *saveStruct);
    void WriteToSave(void *saveStruct);
    int ReadBaseFromSave(Gff4::BlockRef *saveStruct);
    int ReadFromSaveWithData(Gff4::BlockRef *saveStruct);
    int ReadFromSave(Gff4::BlockRef *saveStruct);
    static void DefineSaveStruct(void *templ, void *registry);
    static void __cdecl DefineScriptEventSaveStruct(void *templ, void *registry);
    static void RegisterSaveStructs(Gff4::RootedFile *registry);
    int dueDay;          // +0x4
    int dueMilliseconds; // +0x8
    ObjectId callerId;   // +0xC
    ObjectId targetId;   // +0x10
    int kind;            // +0x14
    // +0x18: the payload, by kind: 1 and 0x1c a saved script situation, 10 and 24 a CScriptEvent,
    // others (animation event, effect, data arrays, a play id) are plain data
    union {
        void *data;
        CVirtualMachineScript *situation;
        CScriptEvent *scriptEvent;
    };
};

// Free functions defined in CAIEvent.cpp, declared here once for all users.
namespace Math
{
float Clamp(float, float, float);
} // namespace Math
