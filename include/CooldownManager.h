#pragma once
#include "Core/ListQueue.h"
#include "CooldownEntry.h"
#include <stddef.h>

class CCCreatureStats;

// A creature's ability cooldowns (CCCreatureStats::Cooldowns 0x0071CA00 makes
// it: operator new 0x24).
class CooldownManager
{
  public:
    CooldownManager(CCCreatureStats *s);                             // 0x0071C660
    ~CooldownManager();                                              // 0x0071C6C0
    void DestroyEntries();                                           // 0x0071C0C0
    CooldownEntry *Find(int ability, ECBase::ECString *tag);         // 0x0071C250
    CooldownEntry *FindOrCreate(int ability, ECBase::ECString *tag); // 0x0071D6D0
    void Remove(int ability, ECBase::ECString *tag);                 // 0x0071C7E0
    void SetCooldown(int ability, ECBase::ECString *tag,
                     float duration);         // 0x0071D630
    void Tick(float dt);                      // 0x0071C840
    Core::ListQueue<CooldownEntry *> known;   // +0x0: every entry; Tick deletes an expired entry only if it is
                                              // not here
    Core::ListQueue<CooldownEntry *> running; // +0x10: entries still counting down
    CCCreatureStats *stats;                   // +0x20
};

typedef char CooldownManager_running_at_0x10[offsetof(CooldownManager, running) == 0x10 ? 1 : -1];
typedef char CooldownManager_stats_at_0x20[offsetof(CooldownManager, stats) == 0x20 ? 1 : -1];
typedef char CooldownManager_size_0x24[sizeof(CooldownManager) == 0x24 ? 1 : -1];
