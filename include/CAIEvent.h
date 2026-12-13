#pragma once
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"

#include <string.h>

namespace Gff4
{
class Template;
} // namespace Gff4

class CScriptEvent;
class CVirtualMachineScript;

typedef unsigned int ObjectId;

// The event kind selects the payload passed by value to CCObject::EventHandler (slot 50).
// Kind 3 passes the word directly to Play as its animation ID (0x00698ABC, 0x00698AD9).
struct AIEventPayload
{
    void *data;

    CVirtualMachineScript *Situation() const
    {
        return static_cast<CVirtualMachineScript *>(data);
    }

    CScriptEvent *ScriptEvent() const
    {
        return static_cast<CScriptEvent *>(data);
    }

    int AnimationId() const
    {
        int id;
        memcpy(&id, &data, sizeof(id));
        return id;
    }
};

class CAIEvent
{
  public:
    virtual ~CAIEvent(); // slot 0, 0x0079BDD0
    CAIEvent();
    unsigned int GetSaveStructType();
    static unsigned int s_saveTemplateBase;
    static unsigned int s_saveTemplateScript;
    void WriteBaseToSave(Gff4::BlockRef *saveStruct);
    void WriteToSaveWithData(Gff4::BlockRef *saveStruct);
    void WriteToSave(Gff4::BlockRef *saveStruct);
    int ReadBaseFromSave(Gff4::BlockRef *saveStruct);
    int ReadFromSaveWithData(Gff4::BlockRef *saveStruct);
    int ReadFromSave(Gff4::BlockRef *saveStruct);
    static void DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry);
    static void __cdecl DefineScriptEventSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry);
    static void RegisterSaveStructs(Gff4::RootedFile *registry);
    int dueDay;             // +0x4
    int dueMilliseconds;    // +0x8
    ObjectId callerId;      // +0xC
    ObjectId targetId;      // +0x10
    int kind;               // +0x14
    AIEventPayload payload; // +0x18
};
