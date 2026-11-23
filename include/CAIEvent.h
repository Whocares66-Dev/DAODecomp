#pragma once
// Keep RootedFile's vector layout helper separate from the standard vector
// used by the save-template helpers.
#pragma push_macro("vector")
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#pragma pop_macro("vector")

#include <string.h>

namespace Gff4 {
// Some includers rename this pointer type after loading the registry header.
class RootedFile;
class BlockRef {
public:
    void SetUInt32(unsigned int fieldId, void* value);
void GetStructField(void* out, unsigned int id);
int GetRawDword(unsigned int id, unsigned int* out);
};
}

typedef unsigned int ObjectId;

class CAIEvent {
public:
    virtual ~CAIEvent();  // slot 0, 0x0079BDD0
    CAIEvent();
    unsigned int GetSaveStructType();
    static unsigned int s_saveTemplateBase;
    static unsigned int s_saveTemplateScript;
    void WriteBaseToSave(Gff4::BlockRef* saveStruct);
    void WriteToSaveWithData(void* saveStruct);
    void WriteToSave(void* saveStruct);
    int ReadBaseFromSave(Gff4::BlockRef* saveStruct);
    int ReadFromSaveWithData(Gff4::BlockRef* saveStruct);
    int ReadFromSave(Gff4::BlockRef* saveStruct);
    static void DefineSaveStruct(void* templ, void* registry);
    static void __cdecl DefineScriptEventSaveStruct(void* templ, void* registry);
    static void RegisterSaveStructs(Gff4::RootedFile* registry);
    int dueDay;  // +0x4 own, 9 files; also: int f4 (used, 1 files)
    int dueMilliseconds;  // +0x8 own, 9 files; also: int f8 (used, 1 files)
    ObjectId callerId;  // +0xC own, 9 files [width from tsv]; also: int fC (used, 1 files)
    ObjectId targetId;  // +0x10 own, 9 files [width from tsv]; also: int f10 (used, 1 files)
    int kind;  // +0x14 own, 9 files; also: int f14 (used, 1 files)
    void* data;  // +0x18 own, 9 files; also: int f18 (used, 1 files)
};
