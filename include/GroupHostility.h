#pragma once
// Drafted by tools/gen_headers.py for GroupHostility: verify and fix; every
// line is from what matched files prove.
#include "ECBase/ECDynArray.h"
#include <stddef.h>
class CCCreature;
class CResGFF;
class HostilityRow;
namespace Gff4
{
class BlockRef;
class RootedFile;
class Template;
} // namespace Gff4

class GroupHostility
{
  public:
    void RefreshPerceptionForGroupChange(unsigned int groupA, unsigned int groupB); // 0x0064B750 (never reads this)
    void ClearHostility();                                           // 0x0064BE80
    HostilityRow *FindHostilityRow(volatile unsigned int group);     // 0x0064B830
    HostilityRow *FindOrCreateHostilityRow(unsigned int group);      // 0x0064BF00
    int ForScript_GetGroupHostility(unsigned int a, unsigned int b); // 0x0064B9A0
    int ForScript_IsObjectHostile(unsigned int a,
                                  unsigned int b); // 0x0064BB40: returns IsCreatureHostile 0x0064B900's eax
                                                   // (CCCreature::IsHostileTo 0x006A2B80 returns it)
    int ForScript_SetGroupHostility(unsigned int a, unsigned int b,
                                    int c);           // 0x0064C060
    GroupHostility();                                 // 0x0064BDE0
    int IsCreatureHostile(CCCreature *first, CCCreature *second); // 0x0064B900
    int IsCreatureHostileToGroup(unsigned int group,
                                 CCCreature *creature); // 0x0064B9E0
    void Load(const Gff4::BlockRef &saveReader);        // 0x0064C310
    int LoadMasterlist(CResGFF *dataSource);            // 0x0064C100
    static void Save(Gff4::Template *parent,
                     Gff4::RootedFile *file);       // 0x0064C260
    void SaveHostility(Gff4::BlockRef *saveStruct); // 0x0064BA50
    ~GroupHostility();                              // 0x0064C3C0

    // FindHostilityRow 0x0064B830 falls back to
    // ECBase::ECDynArray<HostilityRow*>::s_default (0x00C348B8)
    ECBase::ECDynArray<HostilityRow *> *hostility; // +0x0
};
typedef char GroupHostility_off_hostility[offsetof(GroupHostility, hostility) == 0x0 ? 1 : -1];
