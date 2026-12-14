#pragma once
// sizeof 0x6C (structs.csv: PlotManager::PlotManager's allocation).
#include <stddef.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "LocString.h"
#include "Resources.h"
namespace Gff4
{
class RootedFile;
}

namespace Gff4
{
class BlockRef;
}

class PlotManager
{
  public:
    class PlotEntry
    {
      public:
        unsigned int resourceIndex; // +0x0: resource index into PlotManager::resources (-1 if unknown)
        unsigned int plotIndex;     // +0x4: plot index within that PLO resource (-1 if unknown)
        unsigned int flags[4];      // +0x8: plot flag words 0..3 (flags 0..127)
    };

    PlotManager();                                                             // 0x0075DAC0
    ~PlotManager();                                                            // 0x0075E9F0
    static unsigned int __cdecl BuildSaveTemplate(Gff4::RootedFile *registry); // 0x0075D7F0
    void Clear();                                                              // 0x0075DB30
    LocString GetFlagJournalText(ECBase::ECString *plotGuid, int flagId);      // 0x0075F520
    ECBase::ECString GetFlagName(ECBase::ECString *plotGuid, int flagId);      // 0x0075F420
    int GetFlagRewardId(ECBase::ECString *plotGuid, int flag);                 // 0x0075F710
    bool GetPlotAllowPausing(ECBase::ECString *plotGuid);                      // 0x0075F350
    bool GetPlotFlag(const ECBase::ECString *guid, int flag, char runScript,
                     int owner);                                      // 0x0075EA60
    LocString GetPlotName(ECBase::ECString *plotGuid);                // 0x0075ED50
    ECBase::ECString GetPlotResRef(ECBase::ECString *plotGuid);       // 0x0075F070
    LocString GetRootPlotName(const ECBase::ECString &guid);          // 0x0075EE60
    ECBase::ECString GetRootPlotResRef(const ECBase::ECString &guid); // 0x0075F160
    bool HasFlag(const ECBase::ECString *plotGuid, int flag);         // 0x0075F640
    void SetPlotFlag(const ECBase::ECString &guid, int flag, bool value, bool callScript,
                     unsigned owner);                                              // 0x0075F7E0
    bool GetPlotGuidByResRef(ECBase::ECString *resRef, ECBase::ECString *guidOut); // 0x0075CB30
    bool LoadPlotResources();                                                      // 0x0075DB80
    void Load(Gff4::BlockRef *saveStruct);                                         // 0x0075E300
    void WriteToSave(Gff4::BlockRef *plmr);                                        // 0x0075CE00
    PlotEntry *FindPlot(const ECBase::ECString *key);                              // 0x0075E850
    void ShowAllCodexEntries();                                                    // 0x00760250
    // The plot helpers below never read this (defined in the plots unit).
    bool GetStoredFlag(const unsigned int *words, unsigned int flag); // 0x0075BC70
    bool IsCodexType(int entryType);                                  // 0x0075BCB0
    bool IsPlotGroupType(int entryType);                              // 0x0075BCA0
    bool IsTutorialType(int entryType);                               // 0x0075BCF0
    bool RunPlotScript(int eventType, const ECBase::ECString &script, const ECBase::ECString &templateResRef,
                       const ECBase::ECString &plotGuid, int entryType, int flag, int ownerId, unsigned char newValue,
                       unsigned char oldValue);                             // 0x0075BEA0
    void SetStoredFlag(unsigned int *words, unsigned int flag, bool value); // 0x0075BC40

    ECBase::ECHashMap<ECBase::ECString, PlotEntry> plots; // +0x0, 0x5C bytes (hash_map, key +0x28, default entry +0x44)
    ECBase::ECDynArray<Resources> resources;              // +0x5C
};
