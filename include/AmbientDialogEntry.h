#pragma once
#include "Resources.h"

class Conversation;

class AmbientDialogEntry
{
  public:
    AmbientDialogEntry(unsigned int owner, void *conversation, double time);
    ~AmbientDialogEntry();
    bool IsReady();
    int owner;                  // +0x0 own, 1 files [type?]; also: ObjectId owner (structs.csv, 1
                                // files)
    unsigned int speaker;       // +0x4 own, 1 files; also: ObjectId speaker
                                // (structs.csv, 1 files)
    unsigned int listener;      // +0x8 own, 1 files; also: ObjectId listener
                                // (structs.csv, 1 files)
    Conversation *conversation; // +0xC own, 1 files
    float timer;                // +0x10 own, 1 files; also: float unk10 (used, 1 files)
    char pad_0014[0x4];         // +0x14 unproven
    double startTime;           // +0x18 own, 1 files
    int floatyId;               // +0x20 own, 1 files
    bool revertAnim;            // +0x24 own, 1 files
    char pad_0025[0x3];         // +0x25 unproven
    int line;                   // +0x28 own, 1 files
    bool armed;                 // +0x2C own, 2 files
    bool projectLoaded;         // +0x2D own, 2 files; also: bool flag (used, 1 files)
    char pad_002E[0x2];         // +0x2E unproven
    Resources faceResource;     // +0x30 own, 3 files [width from tsv]
    Resources bankResource;     // +0x34 own, 3 files [width from tsv]
};
