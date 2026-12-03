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

static __forceinline Gff4::StructReader *GetPlotStructOut(Plots *self, Gff4::StructReader *out, unsigned int index)
{
    typedef Gff4::StructReader *(Plots::*OutFn)(Gff4::StructReader *, unsigned int);
    return (self->*reinterpret_cast<OutFn>(&Plots::GetPlotStruct))(out, index);
}

static __forceinline Gff4::StructReader *GetFlagAssistStructOut(Plots *self, Gff4::StructReader *out,
                                                                unsigned int plotIndex, int flagId, unsigned int index)
{
    typedef Gff4::StructReader *(Plots::*OutFn)(Gff4::StructReader *, unsigned int, int, unsigned int);
    return (self->*reinterpret_cast<OutFn>(&Plots::GetFlagAssistStruct))(out, plotIndex, flagId, index);
}

// FUNCTION: 0x0075C250
Gff4::StructReader *Plots::FindFlagStruct(Gff4::StructReader *out, unsigned int plotIndex, int flagId)
{
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0x32c8);
    Gff4::ListReader list;
    reader->ReadList(&list, field);
    int target = flagId;
    unsigned int i;
    for (i = 0; HasFlagElement(list, i); i++)
    {
        new (&plot) Gff4::StructReader(ReadFlagElement(list, i));
        plotIndex = 0;
        Gff4::Field *f = plot.GetTemplateView(&view)->FindFieldById(0x32c9);
        if (plot.ReadDword(f, &plotIndex) == target)
        {
            *out = plot;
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
const wchar_t *Plots::GetPlotGuid(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(13007);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &defaultValue));
}

// FUNCTION: 0x0075C3E0
const wchar_t *Plots::GetPlotTemplateResRef(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(3);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &defaultValue));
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
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(13009);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &defaultValue));
}

// FUNCTION: 0x0075C510
unsigned int Plots::GetPlotEntryType(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(13022);
    return reader->ReadDword(field, &defaultValue);
}

// FUNCTION: 0x0075C560
int Plots::GetPlotPriority(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(13010);
    return reader->ReadDword(field, &defaultValue);
}

// FUNCTION: 0x0075C5B0
bool Plots::GetPlotAllowPausing(unsigned int line)
{
    unsigned char flag = 0;
    Gff4::TemplateView view;
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plot, line);
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0x32df);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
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

// FUNCTION: 0x0075CA20
int Plots::GetFlagAssistAdvancesPlot(unsigned int plot, int flag, unsigned int index)
{
    Gff4::StructReader assist;
    unsigned char defaultValue = 0;
    Gff4::TemplateView view;
    Gff4::StructReader *reader = GetFlagAssistStructOut(this, &assist, plot, flag, index);
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0x32dd);
    return reader->ReadByte(field, &defaultValue) != 0;
}

// FUNCTION: 0x0075CA80
int Plots::GetFlagIdByIndex(unsigned int plot, unsigned int index)
{
    Gff4::ListReader list;
    Gff4::TemplateView view;
    int result = -1;
    Gff4::StructReader plotReader;
    Gff4::StructReader *reader = GetPlotStructOut(this, &plotReader, plot);
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0x32c8);
    reader->ReadList(&list, field);
    unsigned int *cp = list.first;
    if (cp != 0)
    {
        unsigned int count = *(volatile unsigned int *)cp;
        if (count > index)
        {
            new (&plotReader) Gff4::StructReader(ReadFlagElement(list, index));
            if (plotReader.dataPtr != 0)
            {
                plot = 0;
                Gff4::Field *f2 = plotReader.GetTemplateView(&view)->FindFieldById(0x32c9);
                result = plotReader.ReadDword(f2, &plot);
            }
        }
    }
    return result;
}

// FUNCTION: 0x0075C890
ECBase::ECString Plots::GetParentPlot(unsigned int plot)
{
    return GetPlotStruct(plot).ReadWStringById(0x32d9, ECBase::ECString());
}

// FUNCTION: 0x0075C980
ECBase::ECString Plots::GetFlagAssistTag(unsigned int plot, int flag, unsigned int index)
{
    return GetFlagAssistStruct(plot, flag, index).ReadWStringById(0x32dc, ECBase::ECString());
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
