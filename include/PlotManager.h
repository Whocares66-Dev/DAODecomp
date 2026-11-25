#pragma once
// sizeof 0x6C (structs.csv: PlotManager::PlotManager's allocation).
#include <stddef.h>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "LocString.h"
#include "PlotEntry.h"

class PlotManager {
public:
    PlotManager();  // 0x0075DAC0
    ~PlotManager();  // 0x0075E9F0
    void* InitMapWithDefault(PlotEntry args);  // 0x0075DA30 (the map's constructor body)
    static unsigned int __cdecl BuildSaveTemplate(void* registry);  // 0x0075D7F0
    void Clear();  // 0x0075DB30
    LocString GetFlagJournalText(void* plotGuid, int flagId);  // 0x0075F520
    ECBase::ECString GetFlagName(void* plotGuid, int flagId);  // 0x0075F420
    int GetFlagRewardId(void* plotGuid, int flag);  // 0x0075F710
    bool GetPlotAllowPausing(void* plotGuid);  // 0x0075F350
    bool GetPlotFlag(void* guid, int flag, char runScript, int owner);  // 0x0075EA60
    LocString GetPlotName(void* plotGuid);  // 0x0075ED50
    ECBase::ECString GetPlotResRef(void* plotGuid);  // 0x0075F070
    LocString GetRootPlotName(void* guid);  // 0x0075EE60
    ECBase::ECString GetRootPlotResRef(void* guid);  // 0x0075F160
    bool HasFlag(void* plotGuid, int flag);  // 0x0075F640
    void SetPlotFlag(void* guid, int flag, bool value, bool callScript, unsigned owner);  // 0x0075F7E0
    bool GetPlotGuidByResRef(void* resRef, void* guidOut);  // 0x0075CB30
    bool LoadPlotResources();  // 0x0075DB80
    void Load(void* saveStruct);  // 0x0075E300
    void* FindPlot(void* key);  // 0x0075E850
    void ShowAllCodexEntries();  // 0x00760250

    stdext::hash_map<ECBase::ECString, PlotEntry> plots;  // +0x0, 0x28 bytes
    ECBase::ECString defaultKey;  // +0x28
    PlotEntry defaultEntry;  // +0x44
    ECBase::ECDynArray<unsigned int> resources;  // +0x5C
};
typedef char PlotManager_off_plots[offsetof(PlotManager, plots) == 0x0 ? 1 : -1];
typedef char PlotManager_off_defaultKey[offsetof(PlotManager, defaultKey) == 0x28 ? 1 : -1];
typedef char PlotManager_off_defaultEntry[offsetof(PlotManager, defaultEntry) == 0x44 ? 1 : -1];
typedef char PlotManager_off_resources[offsetof(PlotManager, resources) == 0x5C ? 1 : -1];
typedef char PlotManager_size[sizeof(PlotManager) == 0x6C ? 1 : -1];
