#pragma once

#include <string.h>
#include <Gff4/TypeWord.h>

namespace Gff4 {
class BlockRef {
public:
    void SetUInt8(unsigned int fieldId, void* value);
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    void GetStructField(void* out, unsigned int id);
};
}

class CDataArrays {
public:
    virtual ~CDataArrays() {}
    int GetFlag(unsigned int index);
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
    void SetFlag(unsigned int index, int value);
static unsigned int __cdecl DefineSaveStruct(void* templateSet);
};

class SubAction {
public:
    SubAction();
    void FreeData();
    float GetProgress();
    void Write(Gff4::BlockRef* structRef);
    static int __cdecl BuildSaveTemplate(void* builder);
    static int __stdcall RemainingMs(SubAction* self);
    int type;  // +0x0 own, 3 files; also: int id (used, 1 files)
    unsigned char uninterruptible;  // +0x4 own, 3 files; also: uint8_t uninterruptible (structs.csv, 1 files)
    char pad_0005[0x3];  // +0x5 unproven
    int savedField415D;  // +0x8 own, 3 files
    int elapsedMs;  // +0xC own, 5 files; also: int field0C (used, 1 files), int f0c (used, 1 files), int unk0C (used, 1 files)
    int savedField415F;  // +0x10 own, 3 files; also: int field10 (used, 1 files)
    int durationMs;  // +0x14 own, 5 files; also: int field14 (used, 3 files), int f14 (used, 1 files)
    int startDelayMs;  // +0x18 own, 3 files
    CDataArrays* data;  // +0x1C own, 3 files; also: CDataArrays * arrays (used, 22 files)
};

