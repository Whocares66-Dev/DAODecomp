#pragma once
// sizeof 0xC; 0 virtual slots of its own, 0 overrides.
#include <stddef.h>

class PartyStoredItem
{
  public:
    unsigned int ownerId; // +0x0
    unsigned int slot;    // +0x4
    unsigned int weaponSet; // +0x8
};
