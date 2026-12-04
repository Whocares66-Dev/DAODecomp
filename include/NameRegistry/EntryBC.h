#pragma once

#include "../NameRegistry.h"

class NameRegistry::EntryBC
{
  public:
    ~EntryBC();
    NameRegistryString name0;  // +0x0
    char pad_001C[0x14];       // +0x1C unproven
    NameRegistryString name30; // +0x30
    NameRegistryString name4c; // +0x4C
    char pad_0068[0x24];       // +0x68 unproven
    int *p8c;                  // +0x8C
    NameRegistryString *p90;   // +0x90
    int *p94;                  // +0x94
    int *p98;                  // +0x98
    int *p9c;                  // +0x9C
    NameRegistryString *pa0;   // +0xA0
    int *pa4;                  // +0xA4
    int *pa8;                  // +0xA8
    char pad_00AC[0x10];       // +0xAC unproven
};
