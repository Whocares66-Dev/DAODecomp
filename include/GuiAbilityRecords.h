#pragma once
// Drafted by tools/gen_headers.py for GuiAbilityRecords: verify and fix; every
// line is from what matched files prove.
#include "SmartData/Attribute.h"
#include <stddef.h>

class Ability;

class GuiAbilityRecords
{
  public:
    static Ability *__cdecl Find(unsigned int abilityId); // 0x0062C730
    // 0x0062CD20: cdecl (the caller pops 8 at 0x00716031), the root of an
    // ability's prerequisite chain, walked at most maxSteps times; unsigned
    // (FirstPrereqOf 0x00715F70 converts it with the 2^32 correction at
    // 0x00716040)
    static unsigned int __cdecl FindPrereqRoot(unsigned int abilityId, int maxSteps);

    char pad_0000[0x68]; // +0x0 nothing proves a field here
    char unk68[4];       // +0x68, type SmartData::Attribute not declarable here
    char pad_006C[0xFC]; // +0x6C nothing proves a field here
    char attr168[16];    // +0x168, type SmartData::Attribute not declarable here
    char attr178[16];    // +0x178, type SmartData::Attribute not declarable here
    char attr188[16];    // +0x188, type SmartData::Attribute not declarable here
    char attr198[16];    // +0x198, type SmartData::Attribute not declarable here
    char pad_01A8[0x50]; // +0x1A8 nothing proves a field here
    char attr1f8[16];    // +0x1F8, type SmartData::Attribute not declarable here
};
