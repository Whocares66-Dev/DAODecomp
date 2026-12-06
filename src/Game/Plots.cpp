// The original translation unit of the object 0x0075BC40..0x0075CB30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Plots.h"
#include "CRules.h"
#include "CCCreature.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "CVirtualMachine.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include <new>

extern CRules *g_rules;

#include <StdWString.h>
#include "LocString.h"

namespace LocalisedString
{
LocString __cdecl ReadGFF4(const void *base, int offset);

LocString __cdecl ReadGFF4(const char *base, int offset);

} // namespace LocalisedString

#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

typedef std::wstring WideString;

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

// FUNCTION: 0x0075BC70
bool Plots::GetStoredFlag(const unsigned int *words, unsigned int flag)
{
    if ((flag >> 5) > 3)
    {
        return false;
    }
    return (1u << (flag & 0x1f) & words[flag >> 5]) != 0;
}

// FUNCTION: 0x0075BCA0
bool Plots::IsPlotGroupType(int entryType)
{
    return entryType == 0xe;
}

// FUNCTION: 0x0075BCB0
bool Plots::IsCodexType(int entryType)
{
    int result = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(0x6c);
    if (table)
    {
        table->GetIntByRowId(entryType, 0xeb84ee4d, &result);
    }
    return result != 0;
}

// FUNCTION: 0x0075BCF0
bool Plots::IsTutorialType(int entryType)
{
    int result = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(0x6c);
    if (table != 0)
    {
        int *out = &result;
        table->GetIntByRowId(entryType, 0x12e4743c, out);
    }
    return result != 0;
}

// From src/Resources/0x0075BD30_LocalisedString_ReadGFF4.cpp
// FUNCTION: 0x0075BD30
LocString __cdecl LocalisedString::ReadGFF4(const void *base, volatile int offset)
{
    const char *data = static_cast<const char *>(base);
    LocString result;
    const int fieldOffset = offset;
    const unsigned int stringId = *reinterpret_cast<const unsigned int *>(data + fieldOffset);
    const int textOffset = *reinterpret_cast<const int *>(data + fieldOffset + 4);
    result.stringId = stringId;

    if (textOffset != 0)
    {
        const wchar_t *chars;
        switch (textOffset)
        {
        case -1:
            chars = L"";
            break;
        default:
            // The UTF-16 text follows a four-byte length.
            chars = reinterpret_cast<const wchar_t *>(data + textOffset + 4);
            break;
        }
        result.SetText(chars);
    }
    return result;
}

// From src/Resources/0x0075BE70_LocalisedString_ReadGFF4.cpp
// FUNCTION: 0x0075BE70
LocString __cdecl LocalisedString::ReadGFF4(const char *base, int offset)
{
    return LocalisedString::ReadGFF4(static_cast<const void *>(base), offset);
}

static __forceinline CCPlayer *ExoPlayer(CClientExoApp *app)
{
    return app->player;
}

static __forceinline CCParty *PlayerParty(CCPlayer *player)
{
    return player->party;
}

static __forceinline CScriptEvent *CreatePlotEvent(int type, CCObject *object)
{
    CScriptEvent *event = new CScriptEvent;
    if (event)
    {
        event->type = type;
        event->creator = object->CGameObject_data.Get();
    }
    return event;
}

// FUNCTION: 0x0075BEA0
bool Plots::RunPlotScript(int eventType, const ECBase::ECString &script, const ECBase::ECString &templateResRef,
                          const ECBase::ECString &plotGuid, int entryType, int flag, int ownerId,
                          unsigned char newValue, unsigned char oldValue)
{
    int result = -1;
    CCParty *party = PlayerParty(ExoPlayer(g_clientExoApp));
    if (party != 0)
    {
        int id = g_clientExoApp->GetControlledCreatureId();
        CCObject *obj = g_clientExoApp->GetCreatureById(id);
        if (obj != 0)
        {
            CScriptEvent *ev = CreatePlotEvent(eventType, obj);
            if (ev != 0)
            {
                ev->SetString(0, &plotGuid);
                ev->SetString(1, &templateResRef);
                ev->SetInteger(1, flag);
                ev->SetInteger(2, newValue);
                ev->SetInteger(3, oldValue);
                ev->SetInteger(4, flag > 0x7f);
                ev->SetInteger(5, entryType);
                ev->SetObject(0, ownerId);
                obj->RunScriptWithEvent(ev, (void *)&script);
                int outType;
                int value;
                if (g_pVirtualMachine->GetReturnInteger(&outType, &value) != 0)
                {
                    result = value;
                }
                delete ev;
            }
        }
    }
    bool r = result != 0;
    return r;
}

// From src/Resources/0x0075C030_Gff4_StructReader_ReadLocalisedString.cpp
// FUNCTION: 0x0075C030
LocString Gff4::StructReader::ReadLocalisedString(const void *descriptor, const LocString &defaultValue)
{
    unsigned int local[2];
    if (descriptor != 0)
    {
        unsigned int *pp = (unsigned int *)GetQword_0x0(local);
        unsigned int *obj = (unsigned int *)*pp;
        char *base = (char *)obj + ((ImageHeader *)obj)->dataBase;
        int offset = ((const Field *)descriptor)->offset + (int)dataPtr - (int)base;
        return LocalisedString::ReadGFF4(base, offset);
    }
    return defaultValue;
}

// From src/Resources/0x0075C160_Gff4_StructReader_GetLocalisedString.cpp
// FUNCTION: 0x0075C160
LocString Gff4::StructReader::GetLocalisedString(unsigned int fieldId, const LocString &defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadLocalisedString(f, defaultValue);
}

// FUNCTION: 0x0075C1B0
Gff4::StructReader Plots::GetPlotStruct(unsigned int index)
{
    Gff4::StructReader root;
    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    Gff4::TemplateView view;
    Gff4::Field *fd = root.GetTemplateView(&view)->FindFieldById(0x32d8);
    Gff4::ListReader list;
    unsigned int off;
    if (fd == 0 || (off = *(unsigned int *)(root.dataPtr + fd->offset)) == 0xffffffff)
    {
        list.listAddress = 0;
        list.imageAddress = 0;
        list.imageSize = 0;
        list.elementType = 0xffffffff;
    }
    else
    {
        unsigned int word = static_cast<unsigned short>(fd->typeWord);
        list.listAddress = (unsigned int)((char *)root.image + root.image->dataBase + off);
        list.imageAddress = (unsigned int)root.image;
        list.imageSize = root.imageSize;
        list.elementType = word;
    }
    return list.GetStructElement(index);
}

static __forceinline Gff4::StructReader ReadFlagElement(Gff4::ListReader &list, unsigned int index) throw()
{
    return list.GetStructElement(index);
}

static __forceinline bool HasFlagElement(const Gff4::ListReader &list, unsigned int index)
{
    return list.first != 0 && index < *list.first;
}

static __forceinline void ReadStructList(Gff4::StructReader &reader, Gff4::ListReader *list, unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(fieldId);
    reader.ReadList(list, field);
}

static __forceinline const wchar_t *ReadStructString(Gff4::StructReader &reader, unsigned int fieldId,
                                                     const wchar_t **defaultValue)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(fieldId);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, defaultValue));
}

static __forceinline unsigned int ReadStructDword(Gff4::StructReader &reader, unsigned int fieldId,
                                                  unsigned int *defaultValue)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(fieldId);
    return reader.ReadDword(field, defaultValue);
}

static __forceinline unsigned char ReadStructByte(Gff4::StructReader &reader, unsigned int fieldId,
                                                  unsigned char *defaultValue)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(fieldId);
    return reader.ReadByte(field, defaultValue);
}

// FUNCTION: 0x0075C250
Gff4::StructReader *Plots::FindFlagStruct(Gff4::StructReader *out, unsigned int plotIndex, int flagId)
{
    Gff4::ListReader list;
    ReadStructList(GetPlotStruct(plotIndex), &list, 0x32c8);
    int target = flagId;
    unsigned int i;
    for (i = 0; HasFlagElement(list, i); i++)
    {
        Gff4::StructReader flag = ReadFlagElement(list, i);
        plotIndex = 0;
        Gff4::TemplateView view;
        Gff4::Field *f = flag.GetTemplateView(&view)->FindFieldById(0x32c9);
        if (flag.ReadDword(f, &plotIndex) == target)
        {
            *out = flag;
            return out;
        }
    }
    out->typeIndex = 0;
    out->image = 0;
    out->imageSize = 0;
    out->dataPtr = 0;
    return out;
}

// FUNCTION: 0x0075C330
Gff4::StructReader Plots::GetFlagAssistStruct(unsigned int plotIndex, int flagId, unsigned int index)
{
    struct Locals
    {
        Gff4::ListReader list;
        Gff4::StructReader found;
        Gff4::TemplateView view;
    } l;
    Gff4::StructReader *reader = FindFlagStruct(&l.found, plotIndex, flagId);
    Gff4::Field *field = reader->GetTemplateView(&l.view)->FindFieldById(0x32db);
    reader->ReadList(&l.list, field);
    return l.list.GetStructElement(index);
}

// FUNCTION: 0x0075C390
inline __declspec(noinline) const wchar_t *Plots::GetPlotGuid(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadStructString(GetPlotStruct(plotIndex), 13007, &defaultValue);
}

// FUNCTION: 0x0075C3E0
inline __declspec(noinline) const wchar_t *Plots::GetPlotTemplateResRef(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadStructString(GetPlotStruct(plotIndex), 3, &defaultValue);
}

// FUNCTION: 0x0075C430
LocString Plots::GetPlotName(unsigned int plotIndex)
{
    return GetPlotStruct(plotIndex).GetLocalisedString(0x32d0, LocString());
}

// FUNCTION: 0x0075C4C0
const wchar_t *Plots::GetPlotScript(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadStructString(GetPlotStruct(plotIndex), 13009, &defaultValue);
}

// FUNCTION: 0x0075C510
inline __declspec(noinline) unsigned int Plots::GetPlotEntryType(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    return ReadStructDword(GetPlotStruct(plotIndex), 13022, &defaultValue);
}

// Still a forced emission: PlotManager.cpp defines GetPlotGuid, GetPlotTemplateResRef and GetPlotEntryType
// inline too (it expands GetPlotTemplateResRef in 0x0075CB30, Load and FindPlot and calls the out-of-line
// copies elsewhere), so the original declared them inline and this object emitted the out-of-line copies from
// a caller not known yet.
unsigned int dao_emit_Plots_comdats(Plots *p, unsigned int idx)
{
    p->GetPlotGuid(idx);
    p->GetPlotTemplateResRef(idx);
    return p->GetPlotEntryType(idx);
}

// FUNCTION: 0x0075C560
int Plots::GetPlotPriority(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    return ReadStructDword(GetPlotStruct(plotIndex), 13010, &defaultValue);
}

// FUNCTION: 0x0075C5B0
bool Plots::GetPlotAllowPausing(unsigned int line)
{
    unsigned char flag = 0;
    return ReadStructByte(GetPlotStruct(line), 0x32df, &flag) != 0;
}

// FUNCTION: 0x0075C600
const wchar_t *Plots::GetFlagName(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = (int)L"";
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(0x32ca);
        return (const wchar_t *)local.ReadStringPtr(field, &flagId);
    }
    return (const wchar_t *)L"";
}

// FUNCTION: 0x0075C660
int Plots::GetFlagReward(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = 0;
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(0x32cb);
        return local.ReadDword(field, reinterpret_cast<unsigned int *>(&flagId));
    }
    return 0;
}

// FUNCTION: 0x0075C6C0
void *Plots::GetFlagAreaLocationTag(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = (int)L"";
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(0x32da);
        return local.ReadStringPtr(field, &flagId);
    }
    return L"";
}

// FUNCTION: 0x0075C720
LocString Plots::GetFlagJournalText(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    FindFlagStruct(&reader, plotIndex, flagId);
    if (reader.dataPtr != 0)
        return reader.GetLocalisedString(0x32cc, LocString());
    return LocString();
}

// FUNCTION: 0x0075C7D0
bool Plots::GetFlagEndsPlot(unsigned int plotIndex, unsigned int flagId)
{
    struct Locals
    {
        Gff4::StructReader reader;
        Gff4::TemplateView view;
    } l;
    FindFlagStruct(&l.reader, plotIndex, flagId);
    if (l.reader.dataPtr != 0)
    {
        ((unsigned char *)&flagId)[0] = 0;
        Gff4::Field *field = l.reader.GetTemplateView(&l.view)->FindFieldById(0x32cd);
        return l.reader.ReadByte(field, (unsigned char *)&flagId) != 0;
    }
    return false;
}

// FUNCTION: 0x0075C830
void *Plots::GetFlagOfferID(unsigned int plot, unsigned int flag)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plot, flag);
    if (local.dataPtr != 0)
    {
        flag = (int)L"";
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(0x32e0);
        return local.ReadStringPtr(field, &flag);
    }
    return L"";
}

// FUNCTION: 0x0075C890
ECBase::ECString Plots::GetParentPlot(unsigned int plot)
{
    return GetPlotStruct(plot).ReadWStringById(0x32d9, ECBase::ECString());
}

// FUNCTION: 0x0075C920
int Plots::GetFlagAssistCount(unsigned int plot, int flag)
{
    Gff4::ListReader list;
    Gff4::StructReader plotReader;
    Gff4::TemplateView view;
    Gff4::StructReader *reader = FindFlagStruct(&plotReader, plot, flag);
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0x32db);
    reader->ReadList(&list, field);
    if (list.first != 0)
        return *list.first;
    return 0;
}

// FUNCTION: 0x0075C980
ECBase::ECString Plots::GetFlagAssistTag(unsigned int plot, int flag, unsigned int index)
{
    return GetFlagAssistStruct(plot, flag, index).ReadWStringById(0x32dc, ECBase::ECString());
}

// FUNCTION: 0x0075CA20
int Plots::GetFlagAssistAdvancesPlot(unsigned int plot, int flag, unsigned int index)
{
    unsigned char defaultValue = 0;
    return ReadStructByte(GetFlagAssistStruct(plot, flag, index), 0x32dd, &defaultValue) != 0;
}

// FUNCTION: 0x0075CA80
int Plots::GetFlagIdByIndex(unsigned int plot, unsigned int index)
{
    Gff4::ListReader list;
    int result = -1;
    ReadStructList(GetPlotStruct(plot), &list, 0x32c8);
    unsigned int count = list.first != 0 ? *list.first : 0;
    if (count > index)
    {
        Gff4::StructReader flag = ReadFlagElement(list, index);
        if (flag.dataPtr != 0)
        {
            plot = 0;
            Gff4::TemplateView view;
            Gff4::Field *f2 = flag.GetTemplateView(&view)->FindFieldById(0x32c9);
            result = flag.ReadDword(f2, &plot);
        }
    }
    return result;
}
