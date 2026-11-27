#include "Plots.h"
#include "CRules.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include <string>
#include <LocString.h>

extern CRules* g_rules;

extern int DAT_00ADEF14;

namespace std {
template<> wstring::~basic_string();
}


// From src/Game/0x0075BC40_Plots_SetStoredFlag.cpp
// FUNCTION: 0x0075BC40
void Plots::SetStoredFlag(unsigned int *words, unsigned int flag, bool value)
{
    unsigned int idx = flag >> 5;
    unsigned int bit = 1u << (flag & 0x1f);
    if (value)
        words[idx] |= bit;
    else
        words[idx] &= ~bit;
}

// From src/Game/0x0075BC70_Plots_GetStoredFlag.cpp
// FUNCTION: 0x0075BC70
bool Plots::GetStoredFlag(const unsigned int *words, unsigned int flag)
{
    if ((flag >> 5) > 3)
    {
        return false;
    }
    return (1u << (flag & 0x1f) & words[flag >> 5]) != 0;
}

// From src/Game/0x0075BCA0_Plots_IsPlotGroupType.cpp
// FUNCTION: 0x0075BCA0
bool __stdcall Plots::IsPlotGroupType(int entryType)
{
    return entryType == 0xe;
}

// From src/Game/0x0075BCB0_Plots_IsCodexType.cpp
// FUNCTION: 0x0075BCB0
bool Plots::IsCodexType(int entryType)
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6c);
    if (table)
    {
        table->GetIntByRowId(entryType, 0xeb84ee4d, &result);
    }
    return result != 0;
}

// From src/Game/0x0075BCF0_Plots_IsTutorialType.cpp
// FUNCTION: 0x0075BCF0
bool Plots::IsTutorialType(int entryType)
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6c);
    if (table != 0)
    {
        int* out = &result;
        table->GetIntByRowId(entryType, 0x12e4743c, out);
    }
    return result != 0;
}

// From src/Game/0x0075C1B0_Plots_GetPlotStruct.cpp
// FUNCTION: 0x0075C1B0
Gff4::StructReader Plots::GetPlotStruct(unsigned int index)
{
    Gff4::StructReader root;
    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    int buf[4];
    Gff4::Field* fd = (Gff4::Field*)((Gff4::TemplateView*)root.GetTemplateView(buf))->FindFieldById(0x32d8);
    Gff4::ListReader list;
    unsigned int off;
    if (fd == 0 || (off = *(unsigned int*)(root.dataPtr + fd->unk08)) == 0xffffffff)
    {
        list.unk0 = 0;
        list.unk4 = 0;
        list.unk8 = 0;
        list.unkC = 0xffffffff;
    }
    else
    {
        unsigned int word = static_cast<unsigned short>(fd->typeWord);
        list.unk0 = (unsigned int)((char*)root.image + *(int*)((char*)root.image + 0x18) + off);
        list.unk4 = (unsigned int)root.image;
        list.unk8 = root.imageSize;
        list.unkC = word;
    }
    return list.GetStructElement(index);
}

// From src/Game/0x0075C600_Plots_GetFlagName.cpp
// FUNCTION: 0x0075C600
const wchar_t* Plots::GetFlagName(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = (int)&DAT_00ADEF14;
        void* field = local.GetTemplateView(buf)->FindFieldById(0x32ca);
        return (const wchar_t*)local.ReadStringPtr(field, &flagId);
    }
    return (const wchar_t*)&DAT_00ADEF14;
}

// From src/Game/0x0075C660_Plots_GetFlagReward.cpp
// FUNCTION: 0x0075C660
int Plots::GetFlagReward(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = 0;
        Gff4::Field* field = local.GetTemplateView(buf)->FindFieldById(0x32cb);
        return local.ReadDword(reinterpret_cast<unsigned int*>(field), reinterpret_cast<unsigned int*>(&flagId));
    }
    return 0;
}

// From src/Game/0x0075C6C0_Plots_GetFlagAreaLocationTag.cpp
// FUNCTION: 0x0075C6C0
void* Plots::GetFlagAreaLocationTag(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = (int)&DAT_00ADEF14;
        void* field = local.GetTemplateView(buf)->FindFieldById(0x32da);
        return local.ReadStringPtr(field, &flagId);
    }
    return &DAT_00ADEF14;
}

// From src/Game/0x0075C720_Plots_GetFlagJournalText.cpp
// FUNCTION: 0x0075C720
LocString* Plots::GetFlagJournalText(LocString* out, unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    volatile int zero = 0;
    FindFlagStruct(&reader, plotIndex, flagId);
    if (reader.dataPtr != 0)
    {
        reader.GetLocalisedString(out, 0x32cc, &static_cast<const LocString&>(LocString()));
        return out;
    }
    out->LocString::LocString();
    return out;
}

// From src/Game/0x0075C7D0_Plots_GetFlagEndsPlot.cpp
// FUNCTION: 0x0075C7D0
bool Plots::GetFlagEndsPlot(unsigned int plotIndex, unsigned int flagId)
{
    struct Locals { Gff4::StructReader reader; int viewBuf[4]; } l;
    FindFlagStruct(&l.reader, plotIndex, flagId);
    if (l.reader.dataPtr != 0)
    {
        ((unsigned char*)&flagId)[0] = 0;
        void* field = l.reader.GetTemplateView(l.viewBuf)->FindFieldById(0x32cd);
        return l.reader.ReadByte(field, (unsigned char*)&flagId) != 0;
    }
    return false;
}

// From src/Game/0x0075C830_Plots_GetFlagOfferID.cpp
// FUNCTION: 0x0075C830
void* Plots::GetFlagOfferID(unsigned int plot, unsigned int flag)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plot, flag);
    if (local.dataPtr != 0)
    {
        flag = (int)&DAT_00ADEF14;
        void* field = local.GetTemplateView(buf)->FindFieldById(0x32e0);
        return local.ReadStringPtr(field, &flag);
    }
    return &DAT_00ADEF14;
}

// FUNCTION: 0x0075C920
int Plots::GetFlagAssistCount(unsigned int plot, int flag)
{
    void* list[4];
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = (Gff4::StructReader *)(FindFlagStruct(local20, plot, flag));
    void* field = reader->GetTemplateView(local10)->FindFieldById(0x32db);
    reader->ReadList(list, field);
    if (list[0] != 0)
        return *(int*)list[0];
    return 0;
}

// FUNCTION: 0x0075CA20
int Plots::GetFlagAssistAdvancesPlot(unsigned int plot, int flag, unsigned int index)
{
 int structBuf[4];
 unsigned char defaultValue = 0;
 int viewBuf[4];
 Gff4::StructReader* reader = (Gff4::StructReader *)(GetFlagAssistStruct(structBuf, plot, flag, index));
 void* field = reader->GetTemplateView(viewBuf)->FindFieldById(0x32dd);
 return reader->ReadByte(field, &defaultValue) != 0;
}
