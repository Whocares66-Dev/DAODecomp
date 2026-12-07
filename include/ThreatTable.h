#pragma once
// sizeof 0x10 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include <stddef.h>
class ThreatEntry;
struct Vec4;

class ThreatTable
{
  public:
    class EntryLess
    {
      public:
        EntryLess() : reserved(false)
        {
        }
        bool operator()(const ThreatEntry &left, const ThreatEntry &right) const;

      private:
        bool reserved;
    };

    int FindEntryIndex(unsigned int objectId);                       // 0x00740D70
    void ForScript_ClearEnemyThreat(unsigned int objectId);          // 0x00741900
    unsigned int ForScript_GetThreatEnemy(unsigned int index);       // 0x00740CC0
    float ForScript_GetThreatValueByIndex(unsigned int index);       // 0x00740D10
    float ForScript_GetThreatValueByObjectID(unsigned int objectId); // 0x00740FA0
    void ForScript_UpdateThreatTable(unsigned int objectId,
                                     float value); // 0x00741D80
    ThreatEntry *GetEntry(unsigned int index);     // 0x00740AF0
    ThreatEntry *GetLastEntry();                   // 0x00741730
    void RemoveAt(unsigned int index);             // 0x00741840
    void Resize(int n);                            // 0x00670BA0
    void Sort(const EntryLess &comparer);          // 0x00741A60
    typedef ECBase::ECDynArray<ThreatEntry> EntryArray;

    ThreatTable();                                          // 0x00741D70
    void UpdateAndSort(float amount, const Vec4 *position); // 0x00741AC0
    ~ThreatTable();                                         // 0x00741EC0

    EntryArray entries;                   // +0x0
    static ThreatEntry s_outOfRangeEntry; // 0x00C0CA74
    static float s_proximityRange;
    static float s_proximityMax;
};
typedef char ThreatTable_off_entries[offsetof(ThreatTable, entries) == 0x0 ? 1 : -1];
typedef char ThreatTable_size[sizeof(ThreatTable) == 0x10 ? 1 : -1];
