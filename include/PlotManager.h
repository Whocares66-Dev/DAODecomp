#pragma once
// sizeof 0x6C (structs.csv: PlotManager::PlotManager's allocation).
#include <stddef.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "LocString.h"
#include "NamedHashMap.h"
#include "PlotEntry.h"
#include "Resources.h"
namespace Gff4 { class RootedFile; }

namespace Gff4
{
class BlockRef;
}

class PlotManager
{
  public:
    PlotManager();                                                 // 0x0075DAC0
    ~PlotManager();                                                // 0x0075E9F0
    void *InitMapWithDefault(PlotEntry args);                      // 0x0075DA30 (the map's constructor body)
    static unsigned int __cdecl BuildSaveTemplate(Gff4::RootedFile *registry); // 0x0075D7F0
    void Clear();                                                  // 0x0075DB30
    LocString GetFlagJournalText(ECBase::ECString *plotGuid, int flagId);      // 0x0075F520
    ECBase::ECString GetFlagName(ECBase::ECString *plotGuid, int flagId);      // 0x0075F420
    int GetFlagRewardId(ECBase::ECString *plotGuid, int flag);                 // 0x0075F710
    bool GetPlotAllowPausing(ECBase::ECString *plotGuid);                      // 0x0075F350
    bool GetPlotFlag(ECBase::ECString *guid, int flag, char runScript,
                     int owner);                    // 0x0075EA60
    LocString GetPlotName(ECBase::ECString *plotGuid);          // 0x0075ED50
    ECBase::ECString GetPlotResRef(ECBase::ECString *plotGuid); // 0x0075F070
    LocString GetRootPlotName(ECBase::ECString *guid);          // 0x0075EE60
    ECBase::ECString GetRootPlotResRef(ECBase::ECString *guid); // 0x0075F160
    bool HasFlag(ECBase::ECString *plotGuid, int flag);         // 0x0075F640
    void SetPlotFlag(ECBase::ECString *guid, int flag, bool value, bool callScript,
                     unsigned owner);                      // 0x0075F7E0
    bool GetPlotGuidByResRef(ECBase::ECString *resRef, ECBase::ECString *guidOut); // 0x0075CB30
    bool LoadPlotResources();                              // 0x0075DB80
    void Load(Gff4::BlockRef *saveStruct);                           // 0x0075E300
    void WriteToSave(Gff4::BlockRef *plmr);                // 0x0075CE00
    PlotEntry *FindPlot(ECBase::ECString *key);                             // 0x0075E850
    void ShowAllCodexEntries();                            // 0x00760250
    // The plot helpers below never read this (defined in the plots unit).
    bool GetStoredFlag(const unsigned int *words, unsigned int flag); // 0x0075BC70
    bool IsCodexType(int entryType);                                  // 0x0075BCB0
    bool IsPlotGroupType(int entryType);                              // 0x0075BCA0
    bool IsTutorialType(int entryType);                               // 0x0075BCF0
    bool RunPlotScript(int eventType, const ECBase::ECString &script, const ECBase::ECString &templateResRef,
                       const ECBase::ECString &plotGuid, int entryType, int flag, int ownerId, unsigned char newValue,
                       unsigned char oldValue); // 0x0075BEA0
    void SetStoredFlag(unsigned int *words, unsigned int flag, bool value); // 0x0075BC40

    DefaultHashMap<ECBase::ECString, PlotEntry> plots; // +0x0, 0x5C bytes (hash_map, key +0x28, default entry +0x44)
    ECBase::ECDynArray<Resources> resources;           // +0x5C
};
typedef char PlotManager_off_plots[offsetof(PlotManager, plots) == 0x0 ? 1 : -1];
typedef char PlotManager_off_resources[offsetof(PlotManager, resources) == 0x5C ? 1 : -1];
typedef char PlotManager_size[sizeof(PlotManager) == 0x6C ? 1 : -1];
