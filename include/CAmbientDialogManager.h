#pragma once
#include "ECBase/ECHashMap.h"
#include "ECBase/ECDynArray.h"

class AmbientDialogEntry;
class SavedBark;
class Conversation;
namespace Gff4
{
class BlockRef;
class RootedFile;
class Template;
} // namespace Gff4

// The ambient dialog manager singleton (CAmbientDialogManager::s_instance
// 0x00C35CF8, created by Get 0x006FEFA0: push 0x44 before ctor 0x006FEF20).
// Layout from the constructor 0x006FEF20: byte at +0 (gateWasShut), an
// ECHashMap at +4 (constructed by 0x00749F20 with defaults stored at +0x2C and
// +0x30 through edi+0x28/+0x2C, so it spans +4..+0x34), a dynamic array at
// +0x34 (constructed by 0x005D27A0, 0x10 bytes).
class CAmbientDialogManager
{
  public:
    bool PlayLine(AmbientDialogEntry *entry);     // 0x006FE4A0
    void ResetEntryTimers();                      // 0x006FE8A0
    void WriteToSave(Gff4::BlockRef *saveStruct); // 0x006FE900
    static int DefineSaveStruct(Gff4::Template *saveTemplate,
                                Gff4::RootedFile *file); // 0x006FECA0
    void ReadFromSave(Gff4::BlockRef *saveStruct);       // 0x006FED90
    CAmbientDialogManager();                             // 0x006FEF20
    static CAmbientDialogManager *Get();                 // 0x006FEFA0
    void EndEntry(unsigned int id, bool flag);           // 0x006FF020
    bool Arm(AmbientDialogEntry *entry, int speakerId, int listenerId,
             int line);                               // 0x006FF190
    void Update(float dt);                            // 0x006FF570
    void Clear(unsigned int id, bool all, bool flag); // 0x006FF8E0
    void StartAmbient(unsigned int ownerId, Conversation *conversation,
                      bool loadFlag); // 0x006FF9E0
    bool RequestLine(unsigned int key, int speakerId, int listenerId,
                     int line); // 0x006FFAA0

    static CAmbientDialogManager *s_instance; // 0x00C35CF8

    bool gateWasShut;                                              // +0x00
    unsigned char pad_0001[3];                                     // +0x01, unproven
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> entries; // +0x04 (0x30 bytes)
    ECBase::ECDynArray<SavedBark *> savedBarks;                    // +0x34 the saved barks (constructed by 0x005D27A0)
};
typedef char CAmbientDialogManager_size[sizeof(CAmbientDialogManager) == 0x44 ? 1 : -1];
