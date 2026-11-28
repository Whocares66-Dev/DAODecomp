#pragma once

#include "../NameRegistry.h"

class NameRegistry::EntryBC
{
  public:
    ~EntryBC();
    NameRegistryString name0;  // +0x0
    char pad_001C[0x14];       // +0x1C unproven
    NameRegistryString name30; // +0x30 own, 1 files
    NameRegistryString name4c; // +0x4C own, 1 files
    char pad_0068[0x24];       // +0x68 unproven
    int *p8c;                  // +0x8C own, 1 files
    NameRegistryString *p90;   // +0x90 own, 1 files
    int *p94;                  // +0x94 own, 1 files
    int *p98;                  // +0x98 own, 1 files
    int *p9c;                  // +0x9C own, 1 files
    NameRegistryString *pa0;   // +0xA0 own, 1 files
    int *pa4;                  // +0xA4 own, 1 files
    int *pa8;                  // +0xA8 own, 1 files
    char pad_00AC[0x10];       // +0xAC unproven
};
