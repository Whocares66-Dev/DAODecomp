#include "CooldownEntry.h"

// From src/Game/0x0071A280_CooldownEntry_CooldownEntry.cpp
// FUNCTION: 0x0071A280
CooldownEntry::~CooldownEntry() {}

// From src/Game/0x0071A8F0_CooldownEntry_CooldownEntry.cpp
// FUNCTION: 0x0071A8F0
CooldownEntry::CooldownEntry(int id, ECBase::ECString *tag, float duration)
    : abilityId(id), tag(*tag), duration(duration), timeLeft(0.0f),
      fractionLeft(0.0f) {}
