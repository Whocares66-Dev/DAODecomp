#pragma once
// AttackRecord: one attack result (0xC bytes). sizeof 0xC; 0 virtual slots of its own, 0 overrides.
#include <stddef.h>

class CCObject;

class AttackRecord
{
  public:
    int result;            // +0x0
    unsigned int targetId; // +0x4
    unsigned int effectId; // +0x8
};
