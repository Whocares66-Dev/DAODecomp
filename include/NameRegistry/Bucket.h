#pragma once

#include "../NameRegistry.h"

class NameRegistry::Bucket
{
  public:
    int unk0;
    NameRegistryString *text4;
    int pad8[14];
    NameRegistryString name40;
    int unk5c; // 0x60-byte stride in NameRegistry::Block.
    ~Bucket();
};
