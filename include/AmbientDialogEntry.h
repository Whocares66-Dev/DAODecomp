#pragma once
#include "Resources.h"

class Conversation;

class AmbientDialogEntry
{
  public:
    AmbientDialogEntry(unsigned int owner, Conversation *conversation, double time);
    ~AmbientDialogEntry();
    bool IsReady();
    int owner;                  // +0x0
    unsigned int speaker;       // +0x4
    unsigned int listener;      // +0x8
    Conversation *conversation; // +0xC
    float timer;                // +0x10
    char pad_0014[0x4];         // +0x14 unproven
    double startTime;           // +0x18
    int floatyId;               // +0x20
    bool revertAnim;            // +0x24
    char pad_0025[0x3];         // +0x25 unproven
    int line;                   // +0x28
    bool armed;                 // +0x2C
    bool projectLoaded;         // +0x2D
    char pad_002E[0x2];         // +0x2E unproven
    Resources faceResource;     // +0x30
    Resources bankResource;     // +0x34
};
