#pragma once
#include "ECBase/ECString.h"
#include "LocString.h"
#include <stddef.h>
namespace Gff4
{
class StructReader;
}

class Plots
{
  public:
    Gff4::StructReader *FindFlagStruct(Gff4::StructReader *out, unsigned int plotIndex,
                                       int flagId); // 0x0075C250
    Gff4::StructReader FindFlagStruct(unsigned int plotIndex,
                                      int flagId); // 0x0075C250 (by-value view)
    void *GetFlagAreaLocationTag(unsigned int plotIndex,
                                 int flagId); // 0x0075C6C0
    int GetFlagAssistAdvancesPlot(unsigned int plot, int flag,
                                  unsigned int index);   // 0x0075CA20
    int GetFlagAssistCount(unsigned int plot, int flag); // 0x0075C920
    Gff4::StructReader GetFlagAssistStruct(unsigned int plotIndex, int flagId,
                                           unsigned int index); // 0x0075C330
    Gff4::StructReader *GetFlagAssistStruct(Gff4::StructReader *out, unsigned int plotIndex, int flagId,
                                            unsigned int index); // 0x0075C330 (return slot)
    ECBase::ECString GetFlagAssistTag(unsigned int plot, int flag,
                                      unsigned int index); // 0x0075C980
    bool GetFlagEndsPlot(unsigned int plotIndex,
                         unsigned int flagId);                   // 0x0075C7D0
    int GetFlagIdByIndex(unsigned int plot, unsigned int index); // 0x0075CA80
    LocString *GetFlagJournalText(LocString *out, unsigned int plotIndex,
                                  int flagId); // 0x0075C720
    LocString GetFlagJournalText(unsigned int plotIndex,
                                 int flagId);                       // 0x0075C720 (by-value view)
    const wchar_t *GetFlagName(unsigned int plotIndex, int flagId); // 0x0075C600
    void *GetFlagOfferID(unsigned int plot, unsigned int flag);     // 0x0075C830
    int GetFlagReward(unsigned int plotIndex, int flagId);          // 0x0075C660
    ECBase::ECString GetParentPlot(unsigned int plot);              // 0x0075C890
    bool GetPlotAllowPausing(unsigned int line);                    // 0x0075C5B0
    unsigned int GetPlotEntryType(unsigned int plotIndex);          // 0x0075C510
    const wchar_t *GetPlotGuid(unsigned int plotIndex);             // 0x0075C390
    LocString GetPlotName(unsigned int plotIndex);                  // 0x0075C430
    int GetPlotPriority(unsigned int plotIndex);                    // 0x0075C560
    const wchar_t *GetPlotScript(unsigned int plotIndex);           // 0x0075C4C0
    Gff4::StructReader GetPlotStruct(unsigned int index);           // 0x0075C1B0
    Gff4::StructReader *GetPlotStruct(Gff4::StructReader *out,
                                      unsigned int index);        // 0x0075C1B0 (return slot)
    const wchar_t *GetPlotTemplateResRef(unsigned int plotIndex); // 0x0075C3E0
    bool GetStoredFlag(const unsigned int *words,
                       unsigned int flag);                // 0x0075BC70
    bool IsCodexType(int entryType);                      // 0x0075BCB0
    static bool __stdcall IsPlotGroupType(int entryType); // 0x0075BCA0
    bool IsTutorialType(int entryType);                   // 0x0075BCF0
    bool RunPlotScript(int eventType, const ECBase::ECString &script, const ECBase::ECString &templateResRef,
                       const ECBase::ECString &plotGuid, int entryType, int flag, int ownerId, unsigned char newValue,
                       unsigned char oldValue); // 0x0075BEA0
    void SetStoredFlag(unsigned int *words, unsigned int flag,
                       bool value); // 0x0075BC40

    Plots()
    {
    }
    Plots(void *d, int s) : data(d), size(s)
    {
    }
    void *data; // +0x0
    int size;   // +0x4
};
typedef char Plots_off_data[offsetof(Plots, data) == 0x0 ? 1 : -1];
typedef char Plots_off_size[offsetof(Plots, size) == 0x4 ? 1 : -1];
typedef char Plots_size[sizeof(Plots) == 0x8 ? 1 : -1];
