#pragma once
#include "ECBase/ECString.h"
#include <string>
#include <stddef.h>
class FlagAssistTag; class LocString; class PlotNameResult; class PlotText;
namespace Gff4 { class StructReader; }

class Plots {
public:
    void* FindFlagStruct(void* out, unsigned int plotIndex, int flagId);  // 0x0075C250
    void* GetFlagAreaLocationTag(unsigned int plotIndex, int flagId);  // 0x0075C6C0
    int GetFlagAssistAdvancesPlot(unsigned int plot, int flag, unsigned int index);  // 0x0075CA20
    int GetFlagAssistCount(unsigned int plot, int flag);  // 0x0075C920
    void *GetFlagAssistStruct(void *out, unsigned int plotIndex, int flagId, unsigned int index);  // 0x0075C330
    FlagAssistTag GetFlagAssistTag(unsigned int plot, int flag, unsigned int index);  // 0x0075C980
    bool GetFlagEndsPlot(unsigned int plotIndex, unsigned int flagId);  // 0x0075C7D0
    int GetFlagIdByIndex(unsigned int plot, unsigned int index);  // 0x0075CA80
    LocString* GetFlagJournalText(LocString* out, unsigned int plotIndex, int flagId);  // 0x0075C720
    const wchar_t* GetFlagName(unsigned int plotIndex, int flagId);  // 0x0075C600
    void* GetFlagOfferID(unsigned int plot, unsigned int flag);  // 0x0075C830
    int GetFlagReward(unsigned int plotIndex, int flagId);  // 0x0075C660
    PlotText GetParentPlot(unsigned int plot);  // 0x0075C890
    bool GetPlotAllowPausing(unsigned int line);  // 0x0075C5B0
    unsigned int GetPlotEntryType(unsigned int plotIndex);  // 0x0075C510
    const wchar_t* GetPlotGuid(unsigned int plotIndex);  // 0x0075C390
    PlotNameResult GetPlotName(unsigned int plotIndex);  // 0x0075C430
    const wchar_t* GetPlotPriority(unsigned int plotIndex);  // 0x0075C560
    const wchar_t* GetPlotScript(unsigned int plotIndex);  // 0x0075C4C0
    Gff4::StructReader GetPlotStruct(unsigned int index);  // 0x0075C1B0
    const wchar_t* GetPlotTemplateResRef(unsigned int plotIndex);  // 0x0075C3E0
    static bool __stdcall GetStoredFlag(const unsigned int *words, unsigned int flag);  // 0x0075BC70
    static bool __stdcall IsCodexType(int entryType);  // 0x0075BCB0
    static bool __stdcall IsPlotGroupType(int entryType);  // 0x0075BCA0
    static bool __stdcall IsTutorialType(int entryType);  // 0x0075BCF0
    static bool __stdcall RunPlotScript(int eventType, const ECBase::ECString& script, const ECBase::ECString& templateResRef, const ECBase::ECString& plotGuid, int entryType, int flag, int ownerId, unsigned char newValue, unsigned char oldValue);  // 0x0075BEA0
    static void __stdcall SetStoredFlag(unsigned int *words, unsigned int flag, bool value);  // 0x0075BC40

    int data;  // +0x0
    int size;  // +0x4
    char pad_0008[0x14];  // +0x8 nothing proves a field here
    int resourceHandle;  // +0x1C
};
typedef char Plots_off_data[offsetof(Plots, data) == 0x0 ? 1 : -1];
typedef char Plots_off_size[offsetof(Plots, size) == 0x4 ? 1 : -1];
typedef char Plots_off_resourceHandle[offsetof(Plots, resourceHandle) == 0x1C ? 1 : -1];
