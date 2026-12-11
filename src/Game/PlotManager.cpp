// PlotManager and Plots, 0x0075BC10..0x00760460. The three inline plot accessors are emitted
// among the Plots methods and used only by the PlotManager methods that follow them.

#include "PCH/GamePCH.h"
#include "Plots.h"
#include "PlotManager.h"
#include "Journal.h"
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
#include "Gff4/RootedFile.h"
#include "CCModule.h"
#include "TutorialControl.h"
#include "Gff4/BlockRef.h"
#include "ECResMan/NameList.h"
#include "Gff4/FieldIds.h"
#include "LocString.h"
#include <cstring>
#include <new>

extern CRules *g_rules;

// FUNCTION: 0x0075BC10
ECBase::ECString Journal::GetStoryPlotResRef()
{
    return storyPlot;
}

// FUNCTION: 0x0075BC40
void PlotManager::SetStoredFlag(unsigned int *words, unsigned int flag, bool value)
{
    unsigned int idx = flag >> 5;
    unsigned int bit = 1u << (flag & 0x1f);
    if (value)
        words[idx] |= bit;
    else
        words[idx] &= ~bit;
}

// FUNCTION: 0x0075BC70
bool PlotManager::GetStoredFlag(const unsigned int *words, unsigned int flag)
{
    if ((flag >> 5) > 3)
    {
        return false;
    }
    return (1u << (flag & 0x1f) & words[flag >> 5]) != 0;
}

// FUNCTION: 0x0075BCA0
bool PlotManager::IsPlotGroupType(int entryType)
{
    return entryType == 0xe;
}

// FUNCTION: 0x0075BCB0
bool PlotManager::IsCodexType(int entryType)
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
bool PlotManager::IsTutorialType(int entryType)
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

namespace LocalisedString
{
// FUNCTION: 0x0075BD30
LocString __cdecl ReadGFF4(const void *base, int offset)
{
    const char *data = static_cast<const char *>(base);
    LocString result;
    const int fieldOffset = offset;
    unsigned int stringId;
    int textOffset;
    memcpy(&stringId, data + fieldOffset, sizeof(stringId));
    memcpy(&textOffset, data + fieldOffset + sizeof(stringId), sizeof(textOffset));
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

// FUNCTION: 0x0075BE70
LocString __cdecl ReadGFF4(const char *base, int offset)
{
    return LocalisedString::ReadGFF4(static_cast<const void *>(base), offset);
}

} // namespace LocalisedString

static inline CCPlayer *ExoPlayer(CClientExoApp *app)
{
    return app->player;
}

static inline CCParty *PlayerParty(CCPlayer *player)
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
bool PlotManager::RunPlotScript(int eventType, const ECBase::ECString &script, const ECBase::ECString &templateResRef,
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
                obj->RunScriptWithEvent(ev, (ECBase::ECString *)&script);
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

// FUNCTION: 0x0075C030
LocString Gff4::StructReader::ReadLocalisedString(const Field *descriptor, const LocString &defaultValue)
{
    ImageView local;
    if (descriptor != 0)
    {
        FileHeader *obj = GetQword_0x0(&local)->data;
        char *base = (char *)obj + obj->dataOffset;
        int offset = descriptor->offset + (int)dataPtr - (int)base;
        return LocalisedString::ReadGFF4(base, offset);
    }
    return defaultValue;
}

// FUNCTION: 0x0075C160
LocString Gff4::StructReader::GetLocalisedString(unsigned int fieldId, const LocString &defaultValue)
{
    TemplateView buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadLocalisedString(f, defaultValue);
}

// FUNCTION: 0x0075C1B0
Gff4::StructReader Plots::GetPlotStruct(unsigned int index)
{
    Gff4::StructReader root;
    GetRootStructReader(&root);
    Gff4::TemplateView view;
    Gff4::Field *fd = root.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotPlots);
    Gff4::ListReader list;
    unsigned int off;
    if (fd == 0 || (off = *(unsigned int *)(root.dataPtr + fd->offset)) == 0xffffffff)
    {
        list.listAddress = 0;
        list.image = 0;
        list.imageSize = 0;
        list.elementType = 0xffffffff;
    }
    else
    {
        unsigned int word = static_cast<unsigned short>(fd->typeWord);
        list.listAddress = (unsigned int)((char *)root.image + root.image->dataOffset + off);
        list.image = root.image;
        list.imageSize = root.imageSize;
        list.elementType = word;
    }
    return list.GetStructElement(index);
}

static inline Gff4::StructReader ReadFlagElement(Gff4::ListReader &list, unsigned int index) throw()
{
    return list.GetStructElement(index);
}

static inline bool HasFlagElement(const Gff4::ListReader &list, unsigned int index)
{
    return list.first != 0 && index < *list.first;
}

static inline void ReadStructList(Gff4::StructReader &reader, Gff4::ListReader *list, unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(fieldId);
    reader.ReadList(list, field);
}

static inline const wchar_t *ReadStructString(Gff4::StructReader &reader, unsigned int fieldId,
                                              const wchar_t **defaultValue)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(fieldId);
    return reader.ReadStringPtr(field, defaultValue);
}

static inline unsigned int ReadStructDword(Gff4::StructReader &reader, unsigned int fieldId, unsigned int *defaultValue)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(fieldId);
    return reader.ReadDword(field, defaultValue);
}

static inline unsigned char ReadStructByte(Gff4::StructReader &reader, unsigned int fieldId,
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
    ReadStructList(GetPlotStruct(plotIndex), &list, Gff4::FieldId::PlotFlags);
    int target = flagId;
    unsigned int i;
    for (i = 0; HasFlagElement(list, i); i++)
    {
        Gff4::StructReader flag = ReadFlagElement(list, i);
        plotIndex = 0;
        Gff4::TemplateView view;
        Gff4::Field *f = flag.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotFlagID);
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
    Gff4::ListReader list;
    Gff4::StructReader found;
    Gff4::TemplateView view;
    Gff4::StructReader *reader = FindFlagStruct(&found, plotIndex, flagId);
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotAssistList);
    reader->ReadList(&list, field);
    return list.GetStructElement(index);
}

// FUNCTION: 0x0075C390
inline const wchar_t *Plots::GetPlotGuid(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadStructString(GetPlotStruct(plotIndex), Gff4::FieldId::PlotGuid, &defaultValue);
}

// FUNCTION: 0x0075C3E0
inline const wchar_t *Plots::GetPlotTemplateResRef(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadStructString(GetPlotStruct(plotIndex), Gff4::FieldId::TemplateResRef, &defaultValue);
}

// FUNCTION: 0x0075C430
LocString Plots::GetPlotName(unsigned int plotIndex)
{
    return GetPlotStruct(plotIndex).GetLocalisedString(Gff4::FieldId::PlotName, LocString());
}

// FUNCTION: 0x0075C4C0
const wchar_t *Plots::GetPlotScript(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadStructString(GetPlotStruct(plotIndex), Gff4::FieldId::PlotScript, &defaultValue);
}

// FUNCTION: 0x0075C510
inline unsigned int Plots::GetPlotEntryType(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    return ReadStructDword(GetPlotStruct(plotIndex), Gff4::FieldId::PlotEntryType, &defaultValue);
}

// FUNCTION: 0x0075C560
int Plots::GetPlotPriority(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    return ReadStructDword(GetPlotStruct(plotIndex), Gff4::FieldId::PlotPriority, &defaultValue);
}

// FUNCTION: 0x0075C5B0
bool Plots::GetPlotAllowPausing(unsigned int line)
{
    unsigned char flag = 0;
    return ReadStructByte(GetPlotStruct(line), Gff4::FieldId::PlotAllowPausing, &flag) != 0;
}

// FUNCTION: 0x0075C600
const wchar_t *Plots::GetFlagName(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        const wchar_t *defaultName = L"";
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotFlagName);
        return local.ReadStringPtr(field, &defaultName);
    }
    return L"";
}

// FUNCTION: 0x0075C660
int Plots::GetFlagReward(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        unsigned int defaultValue = 0;
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotFlagReward);
        return local.ReadDword(field, &defaultValue);
    }
    return 0;
}

// FUNCTION: 0x0075C6C0
const wchar_t *Plots::GetFlagAreaLocationTag(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        const wchar_t *defaultName = L"";
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotFlagAreaLocationTag);
        return local.ReadStringPtr(field, &defaultName);
    }
    return L"";
}

// FUNCTION: 0x0075C720
LocString Plots::GetFlagJournalText(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    FindFlagStruct(&reader, plotIndex, flagId);
    if (reader.dataPtr != 0)
        return reader.GetLocalisedString(Gff4::FieldId::PlotFlagJournal, LocString());
    return LocString();
}

// FUNCTION: 0x0075C7D0
bool Plots::GetFlagEndsPlot(unsigned int plotIndex, unsigned int flagId)
{
    Gff4::StructReader reader;
    Gff4::TemplateView view;
    FindFlagStruct(&reader, plotIndex, flagId);
    if (reader.dataPtr != 0)
    {
        unsigned char defaultValue = 0;
        Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotFlagEndsPlot);
        return reader.ReadByte(field, &defaultValue) != 0;
    }
    return false;
}

// FUNCTION: 0x0075C830
const wchar_t *Plots::GetFlagOfferID(unsigned int plot, unsigned int flag)
{
    Gff4::StructReader local;
    Gff4::TemplateView view;
    FindFlagStruct(&local, plot, flag);
    if (local.dataPtr != 0)
    {
        const wchar_t *defaultName = L"";
        Gff4::Field *field = local.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotFlagOfferID);
        return local.ReadStringPtr(field, &defaultName);
    }
    return L"";
}

// FUNCTION: 0x0075C890
ECBase::ECString Plots::GetParentPlot(unsigned int plot)
{
    return GetPlotStruct(plot).ReadWStringById(Gff4::FieldId::PlotParentPlot, ECBase::ECString());
}

// FUNCTION: 0x0075C920
int Plots::GetFlagAssistCount(unsigned int plot, int flag)
{
    Gff4::ListReader list;
    Gff4::StructReader plotReader;
    Gff4::TemplateView view;
    Gff4::StructReader *reader = FindFlagStruct(&plotReader, plot, flag);
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotAssistList);
    reader->ReadList(&list, field);
    if (list.first != 0)
        return *list.first;
    return 0;
}

// FUNCTION: 0x0075C980
ECBase::ECString Plots::GetFlagAssistTag(unsigned int plot, int flag, unsigned int index)
{
    return GetFlagAssistStruct(plot, flag, index).ReadWStringById(Gff4::FieldId::PlotAssistTag, ECBase::ECString());
}

// FUNCTION: 0x0075CA20
int Plots::GetFlagAssistAdvancesPlot(unsigned int plot, int flag, unsigned int index)
{
    unsigned char defaultValue = 0;
    return ReadStructByte(GetFlagAssistStruct(plot, flag, index), Gff4::FieldId::PlotAssistAdvancesPlot,
                          &defaultValue) != 0;
}

// FUNCTION: 0x0075CA80
int Plots::GetFlagIdByIndex(unsigned int plot, unsigned int index)
{
    Gff4::ListReader list;
    int result = -1;
    ReadStructList(GetPlotStruct(plot), &list, Gff4::FieldId::PlotFlags);
    unsigned int count = list.first != 0 ? *list.first : 0;
    if (count > index)
    {
        Gff4::StructReader flag = ReadFlagElement(list, index);
        if (flag.dataPtr != 0)
        {
            plot = 0;
            Gff4::TemplateView view;
            Gff4::Field *f2 = flag.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotFlagID);
            result = flag.ReadDword(f2, &plot);
        }
    }
    return result;
}

extern CClientOptions *g_ClientOptions;

typedef ECBase::ECHashMap<ECBase::ECString, PlotEntry> PlotMap;

static inline unsigned int ReadPlotDword(Gff4::StructReader &reader, unsigned int id, unsigned int fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadDword(field, &fallback);
}

static inline const wchar_t *ReadPlotString(Gff4::StructReader &reader, unsigned int id, const wchar_t *fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadStringPtr(field, &fallback);
}

static inline bool PlotsHasFlag(Plots &plots, unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    return plots.FindFlagStruct(&reader, plotIndex, flagId)->dataPtr != 0;
}

static inline bool PlotsHasFlagViaReader(Plots &plots, unsigned int plotIndex, int flagId)
{
    bool result = false;
    Gff4::StructReader reader;
    result = plots.FindFlagStruct(&reader, plotIndex, flagId)->dataPtr != 0;
    return result;
}

static inline TutorialControl *ModuleTutorialControl(CCModule *module)
{
    return module->tutorialControl;
}

// FUNCTION: 0x0075CB30
bool PlotManager::GetPlotGuidByResRef(ECBase::ECString *resRef, ECBase::ECString *guidOut)
{
    ECBase::ECString *ref = resRef;
    ECBase::ECString *out = guidOut;
    PlotMap::Cursor cur = plots.First();
    while (cur.second)
    {
        int resIdx = plots.GetValue(cur).resourceIndex;
        if (resIdx != -1)
        {
            Resources res(resources[resIdx]);
            Plots p(res.Data(), res.Size());
            // The lookup uses the first plot in each resource (EBX is zero at 0x0075CBD7).
            if (*ref == ECBase::ECString(p.GetPlotTemplateResRef(0)))
            {
                *out = plots.GetKey(cur);
                return true;
            }
        }
        plots.Next(cur);
    }
    return false;
}

extern "C" void _ReadWriteBarrier();

static inline void CopyBlockRef(Gff4::BlockRef &dest, const Gff4::BlockRef &src)
{
    Gff4::Block *block = src.block;
    unsigned int offset = src.blockOffset;
    unsigned int type = src.offset;
    dest.block = block;
    dest.blockOffset = offset;
    dest.offset = type;
}

// FUNCTION: 0x0075CD70 ECBase::ECHashMap<ECBase::ECString, PlotEntry>::~ECHashMap
template <> ECBase::ECHashMap<ECBase::ECString, PlotEntry>::~ECHashMap()
{
}

// FUNCTION: 0x0075CE00
void PlotManager::WriteToSave(Gff4::BlockRef *plmr)
{
    unsigned int index = 0;
    if (!plmr->block)
        return;
    Gff4::BlockRef list;
    plmr->GetStructListField(&list, Gff4::FieldId::SavegamePlotList);
    if (list.block)
    {
        list.ResizeList(plots.size());
        typedef PlotMap::Cursor Cursor;
        Cursor cursor;
        if (plots.empty())
        {
            cursor.second = false;
        }
        else
        {
            cursor.first = plots.begin();
            cursor.second = true;
        }
        _ReadWriteBarrier();
        while (cursor.second)
        {
            PlotEntry &entry = plots.GetValue(cursor);
            ECBase::ECString name(plots.GetKey(cursor));
            Gff4::BlockRef element;
            CopyBlockRef(element, *list.GetStructListElement(&Gff4::BlockRef(), index));
            element.SetStringById(Gff4::FieldId::SavegamePlotGuid, &name);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags1, entry.flags[0]);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags2, entry.flags[1]);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags3, entry.flags[2]);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags4, entry.flags[3]);
            ++index;
            plots.Next(cursor);
        }
    }
    if (plmr->HasField(Gff4::FieldId::SavegameJournalUnreadCodexList))
    {
        ECBase::ECDynArray<ECBase::ECString> names(0);
        g_clientExoApp->GetJournal()->GetUnreadCodexEntryNames(names);
        Gff4::BlockRef field;
        plmr->GetStructFieldRef(&field, Gff4::FieldId::SavegameJournalUnreadCodexList);
        unsigned int count = names.size();
        field.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
            field.SetListElementString(i, &names[i]);
    }
}

// FUNCTION: 0x0075D0D0 stdext::_Hash<PlotEntry>::_Hash
// FUNCTION: 0x0075D700 ECBase::ECDynArray<Resources>::Clear

// FUNCTION: 0x0075D7F0
unsigned int PlotManager::BuildSaveTemplate(Gff4::RootedFile *registry)
{
    Gff4::Template t2(0x524d4c50);
    Gff4::Template t1(0x4e454c50);
    AddField(t1, Gff4::FieldId::SavegamePlotGuid, 0xe);
    AddField(t1, Gff4::FieldId::SavegamePlotFlags1, 4);
    AddField(t1, Gff4::FieldId::SavegamePlotFlags2, 4);
    AddField(t1, Gff4::FieldId::SavegamePlotFlags3, 4);
    AddField(t1, Gff4::FieldId::SavegamePlotFlags4, 4);
    AddField(t2, Gff4::FieldId::SavegamePlotList, registry->AddTemplate(&t1) | 0xc0000000);
    AddField(t2, Gff4::FieldId::SavegameJournalUnreadCodexList, 0x8000000e);
    return registry->AddTemplate(&t2);
}

// FUNCTION: 0x0075DA30
template <>
ECBase::ECHashMap<ECBase::ECString, PlotEntry>::ECHashMap(PlotEntry value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey()
{
    defaultValue = value;
}

// FUNCTION: 0x0075DAC0
PlotManager::PlotManager()
{
}

// FUNCTION: 0x0075DB30
void PlotManager::Clear()
{
    plots.clear();
    resources.Clear(false);
}

extern const unsigned int DAT_00AF046C;

extern ECBase::ECString g_emptyString;

template __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair();

static inline unsigned int PlotCount(Plots &plots)
{
    __declspec(align(8)) Gff4::StructReader root;
    plots.GetRootStructReader(&root);
    __declspec(align(8)) Gff4::TemplateView view;
    Gff4::Field *field = root.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotPlots);
    if (!field)
        return 0;
    int offset;
    memcpy(&offset, root.dataPtr + field->offset, sizeof(offset));
    if (offset == -1)
        return 0;
    const Gff4::FileHeader *image = root.image;
    const int dataBase = image->dataOffset;
    const char *list = reinterpret_cast<const char *>(image) + dataBase + offset;
    unsigned count = 0;
    if (list)
        memcpy(&count, list, sizeof(count));
    return count;
}

static inline unsigned int ReadPlotWordRef(Gff4::StructReader &plot, unsigned id, unsigned &fallback)
{
    __declspec(align(8)) Gff4::TemplateView view;
    Gff4::Field *field = plot.GetTemplateView(&view)->FindFieldById(id);
    return plot.ReadDword(field, &fallback);
}

static inline const wchar_t *ReadPlotStringRef(Gff4::StructReader &plot, unsigned id, const wchar_t *&fallback)
{
    __declspec(align(8)) Gff4::TemplateView view;
    Gff4::Field *field = plot.GetTemplateView(&view)->FindFieldById(id);
    return plot.ReadStringPtr(field, &fallback);
}

static inline unsigned int PlotWord(Plots &plots, unsigned index, unsigned id, unsigned &fallback)
{
    return ReadPlotWordRef(plots.GetPlotStruct(index), id, fallback);
}

static inline const wchar_t *PlotString(Plots &plots, unsigned index, unsigned id, const wchar_t *&fallback)
{
    return ReadPlotStringRef(plots.GetPlotStruct(index), id, fallback);
}

// FUNCTION: 0x0075DB80
bool PlotManager::LoadPlotResources()
{
    Journal *journal = g_clientExoApp->GetJournal();
    ECResMan::NameList names((ECBase::ECString()));
    {
        ECBase::ECString ext(L"PLO"), empty(L"");
        ECResMan::Manager()->ListNames(&names, &empty, &ext, 0, &g_emptyString);
    }
    unsigned defaultValue;
    const wchar_t *defaultString;
    ECResMan::NameList::Cursor it;
    names.GetFirst(&it);
    while (it.second)
    {
        ECBase::ECString &name = it.second ? *it.first : names.defaultValue;
        Resources res = Resources::Find(name, DAT_00AF046C);
        if (!res.resource)
            continue;
        unsigned resourceIndex = resources.size();
        resources.push_back(res);
        Plots image(res.Data(), res.Size());
        for (unsigned index = 0; index < PlotCount(image); ++index)
        {
            PlotEntry entry;
            ECBase::ECString guid(PlotString(image, index, Gff4::FieldId::PlotGuid, (defaultString = 0)));
            if (plots.HasKey(guid))
            {
                ECBase::ECString filename(PlotString(image, index, Gff4::FieldId::TemplateResRef, (defaultString = 0)));
                filename.append(L".plo");
                if (!filename.EqualsNoCase(name))
                    continue;
            }
            // PlotEntry: resourceIndex, plotIndex, flags[4] = the four 32-bit flag words.
            entry.resourceIndex = resourceIndex;
            entry.plotIndex = index;
            entry.flags[0] = PlotWord(image, index, Gff4::FieldId::PlotFlags1, defaultValue = 0);
            entry.flags[1] = PlotWord(image, index, Gff4::FieldId::PlotFlags2, defaultValue = 0);
            entry.flags[2] = PlotWord(image, index, Gff4::FieldId::PlotFlags3, defaultValue = 0);
            entry.flags[3] = PlotWord(image, index, Gff4::FieldId::PlotFlags4, defaultValue = 0);
            plots[guid] = entry;
            unsigned type = PlotWord(image, index, Gff4::FieldId::PlotEntryType, defaultValue = 0);
            if (IsCodexType(type) && journal)
            {
                ECBase::ECString entryName(
                    PlotString(image, index, Gff4::FieldId::TemplateResRef, (defaultString = 0)));
                LocString text = image.GetPlotName(index);
                journal->AddCodexEntry(type, entryName, static_cast<const TlkString &>(text));
            }
            if (IsPlotGroupType(type) && journal)
            {
                const wchar_t *groupDefault;
                ECBase::ECString groupName(PlotString(image, index, Gff4::FieldId::TemplateResRef, (groupDefault = 0)));
                LocString text = image.GetPlotName(index);
                journal->AddPlotGroup(groupName, text);
            }
        }
        names.GetNext_0xC(&it);
    }
    {
        ECBase::ECString empty(L"");
        journal->AddPlotGroup(empty, LocString(0x557f7));
    }
    journal->SortCodexEntries();
    return true;
}

static inline unsigned int GetDwordOrZero(Gff4::BlockRef &item, unsigned int id)
{
    unsigned int zero = 0;
    return item.GetRawDword(id, zero);
}

// PlotEntry: resourceIndex, plotIndex, flags[4] = the four 32-bit flag words.
static __forceinline void ReadPlotFlags(PlotEntry &entry, Gff4::BlockRef &item)
{
    entry.flags[0] = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags1);
    entry.flags[1] = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags2);
    entry.flags[2] = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags3);
    entry.flags[3] = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags4);
}

// FUNCTION: 0x0075E300
void PlotManager::Load(Gff4::BlockRef *saveStruct)
{
    Gff4::BlockRef *save = saveStruct;
    if (!save->block)
        return;

    Gff4::BlockRef list;
    save->GetStructListField(&list, Gff4::FieldId::SavegamePlotList);
    if (list.block)
    {
        unsigned int count = list.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef temp;
            Gff4::BlockRef *__restrict element = list.GetStructListElement(&temp, i);
            Gff4::BlockRef item = *element;
            if (item.block)
            {
                void *const empty = 0;
                ECBase::ECString key = item.GetStringById(Gff4::FieldId::SavegamePlotGuid,
                                                          *reinterpret_cast<const ECBase::ECString *>(&empty));
                if (!plots.empty() && plots.find(key) != plots.end())
                {
                    ReadPlotFlags(*plots.Find(key), item);
                }
                else
                {
                    PlotEntry entry;
                    entry.plotIndex = -1;
                    entry.resourceIndex = -1;
                    ReadPlotFlags(entry, item);
                    plots[key] = entry;
                }
            }
        }
    }

    ECBase::ECDynArray<ECBase::ECString> unread(0);
    if (save->HasField(Gff4::FieldId::SavegameJournalUnreadCodexList))
    {
        Gff4::BlockRef names;
        save->GetStructFieldRef(&names, Gff4::FieldId::SavegameJournalUnreadCodexList);
        unsigned int count = names.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            ECBase::ECString s = names.GetListElementString(i);
            unread.push_back(s);
        }
    }

    Journal *journal = g_clientExoApp->GetJournal();
    if (journal)
    {
        PlotMap::Cursor cur = plots.First();
        while (cur.second)
        {
            PlotEntry &entry = plots.GetValue(cur);
            if (entry.resourceIndex != -1)
            {
                Resources res(resources[entry.resourceIndex]);
                Plots p(res.Data(), res.Size());
                if (IsCodexType(p.GetPlotEntryType(entry.plotIndex)))
                {
                    ECBase::ECString name(p.GetPlotTemplateResRef(entry.plotIndex));
                    for (int flag = 0; flag < 128; ++flag)
                    {
                        bool set = GetStoredFlag(entry.flags, flag);
                        if (set)
                        {
                            LocString text = p.GetFlagJournalText(entry.plotIndex, flag);
                            bool isNew = unread.Contains(name);
                            journal->UpdateCodexEntry(&name, flag, &static_cast<const TlkString &>(text), isNew, false,
                                                      false);
                        }
                    }
                }
            }
            plots.Next(cur);
        }
    }
}

// FUNCTION: 0x0075E850
PlotEntry *PlotManager::FindPlot(ECBase::ECString *key)
{
    ECBase::ECString *k = key;
    PlotMap::Base &plotMap = plots;
    if (!plotMap.empty())
    {
        if (plotMap.find(*k) != plotMap.end())
        {
            return &plotMap[*k];
        }
    }
    PlotMap::Cursor cur = plots.First();
    while (cur.second)
    {
        PlotEntry *entry = &plots.GetValue(cur);
        if (entry->resourceIndex != -1)
        {
            Resources res(resources[entry->resourceIndex]);
            Plots p(res.Data(), res.Size());
            if (*k == p.GetPlotTemplateResRef(entry->plotIndex))
            {
                return entry;
            }
        }
        plots.Next(cur);
    }
    return 0;
}

// FUNCTION: 0x0075E9F0
PlotManager::~PlotManager()
{
    Clear();
}

// FUNCTION: 0x0075EA60
bool PlotManager::GetPlotFlag(ECBase::ECString *guid, int flag, char runScript, int owner)
{
    PlotEntry *entry = FindPlot(guid);
    if (entry)
    {
        unsigned int idx = entry->resourceIndex;
        if (idx == 0xffffffff)
            return GetStoredFlag(entry->flags, flag);
        Resources res(resources[idx]);
        Plots pl(res.Data(), res.Size());
        const wchar_t *script = pl.GetPlotScript(entry->plotIndex);
        const wchar_t *tmpl = pl.GetPlotTemplateResRef(entry->plotIndex);
        const wchar_t *guidStr = pl.GetPlotGuid(entry->plotIndex);
        int entryType = pl.GetPlotEntryType(entry->plotIndex);
        if (flag > 0x7f)
        {
            if (script && *script)
            {
                return RunPlotScript(0x1c, script, tmpl, guidStr, entryType, flag, owner, 0, 0);
            }
        }
        else
        {
            if (script && *script && runScript)
            {
                RunPlotScript(0x1c, script, tmpl, guidStr, entryType, flag, owner, 0, 0);
            }
            return GetStoredFlag(entry->flags, flag);
        }
    }
    return false;
}

// FUNCTION: 0x0075ED50
LocString PlotManager::GetPlotName(ECBase::ECString *plotGuid)
{
    LocString name;
    PlotEntry *plot = FindPlot(plotGuid);
    if (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources r(resources[plot->resourceIndex]);
        Plots plots(r.Data(), r.Size());
        name = plots.GetPlotName(plot->plotIndex);
    }
    return name;
}

// FUNCTION: 0x0075EE60
LocString PlotManager::GetRootPlotName(ECBase::ECString *guid)
{
    LocString name;
    PlotEntry *plot = FindPlot(guid);
    while (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources resource(resources[plot->resourceIndex]);
        Plots plots(resource.Data(), resource.Size());
        unsigned int plotIndex = plot->plotIndex;
        if (ReadPlotDword(plots.GetPlotStruct(plotIndex), Gff4::FieldId::PlotEntryType, 0) != 0xe)
        {
            plots.GetPlotName(plot->plotIndex).CopyTo(&name);
        }
        ECBase::ECString parent = plots.GetParentPlot(plot->plotIndex);
        plot = FindPlot(&parent);
    }
    return name;
}

// FUNCTION: 0x0075F070
ECBase::ECString PlotManager::GetPlotResRef(ECBase::ECString *plotGuid)
{
    ECBase::ECString resRef;
    PlotEntry *plot = FindPlot(plotGuid);
    if (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources r(resources[plot->resourceIndex]);
        Plots plots(r.Data(), r.Size());
        resRef.Assign(plots.GetPlotTemplateResRef(plot->plotIndex));
    }
    return resRef;
}

// FUNCTION: 0x0075F160
ECBase::ECString PlotManager::GetRootPlotResRef(ECBase::ECString *guid)
{
    ECBase::ECString result;
    PlotEntry *plot = FindPlot(guid);
    while (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources resource(resources[plot->resourceIndex]);
        Plots plots(resource.Data(), resource.Size());
        unsigned int plotIndex = plot->plotIndex;
        if (ReadPlotDword(plots.GetPlotStruct(plotIndex), Gff4::FieldId::PlotEntryType, 0) != 0xe)
        {
            int index2 = plot->plotIndex;
            result.Assign(ReadPlotString(plots.GetPlotStruct(index2), Gff4::FieldId::TemplateResRef, 0));
        }
        ECBase::ECString parent = plots.GetParentPlot(plot->plotIndex);
        plot = FindPlot(&parent);
    }
    return result;
}

// FUNCTION: 0x0075F350
bool PlotManager::GetPlotAllowPausing(ECBase::ECString *plotGuid)
{
    bool result = false;
    PlotEntry *plot = FindPlot(plotGuid);
    if (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources r(resources[plot->resourceIndex]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetPlotAllowPausing(plot->plotIndex);
    }
    return result;
}

// FUNCTION: 0x0075F420
ECBase::ECString PlotManager::GetFlagName(ECBase::ECString *plotGuid, int flagId)
{
    ECBase::ECString ret;
    PlotEntry *p = FindPlot(plotGuid);
    unsigned int index;
    if (p != 0 && (index = p->resourceIndex) != 0xffffffff)
    {
        Resources local(resources[index]);
        ret.Assign(Plots(local.Data(), local.Size()).GetFlagName(p->plotIndex, flagId));
    }
    return ret;
}

// FUNCTION: 0x0075F520
LocString PlotManager::GetFlagJournalText(ECBase::ECString *plotGuid, int flagId)
{
    LocString text;
    PlotEntry *plot = FindPlot(plotGuid);
    if (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources r(resources[plot->resourceIndex]);
        Plots plots(r.Data(), r.Size());
        text = plots.GetFlagJournalText(plot->plotIndex, flagId);
    }
    return text;
}

// FUNCTION: 0x0075F640
bool PlotManager::HasFlag(ECBase::ECString *plotGuid, int flag)
{
    bool result = false;
    PlotEntry *plot = FindPlot(plotGuid);
    if (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources r(resources[plot->resourceIndex]);
        Plots plots(r.Data(), r.Size());
        result = PlotsHasFlag(plots, plot->plotIndex, flag);
    }
    return result;
}

// FUNCTION: 0x0075F710
int PlotManager::GetFlagRewardId(ECBase::ECString *plotGuid, int flag)
{
    int result = 0;
    PlotEntry *plot = FindPlot(plotGuid);
    if (plot != 0 && plot->resourceIndex != 0xffffffff)
    {
        Resources r(resources[plot->resourceIndex]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetFlagReward(plot->plotIndex, flag);
    }
    return result;
}

// FUNCTION: 0x0075F7E0
void PlotManager::SetPlotFlag(ECBase::ECString *guid, int flag, bool value, bool callScript, unsigned owner)
{
    bool old;
    Journal *journal = g_clientExoApp->GetJournal();
    PlotEntry *entry = FindPlot(guid);
    if (!entry || entry->resourceIndex == 0xffffffff)
        return;
    unsigned int index = entry->resourceIndex;
    Resources resource(resources[index]);
    Plots plots(resource.Data(), resource.Size());
    if (!PlotsHasFlagViaReader(plots, entry->plotIndex, flag))
        return;
    const wchar_t *script = plots.GetPlotScript(entry->plotIndex);
    const wchar_t *plotGuid = plots.GetPlotGuid(entry->plotIndex);
    ECBase::ECString resref(plots.GetPlotTemplateResRef(entry->plotIndex));
    int type = plots.GetPlotEntryType(entry->plotIndex);
    int priority = plots.GetPlotPriority(entry->plotIndex);
    unsigned int *words = entry->flags;
    old = GetStoredFlag(words, flag);
    if (flag > 127)
    {
        if (script && *script)
            RunPlotScript(27, script, resref, plotGuid, type, flag, owner, value, 0);
    }
    else
    {
        if (script && *script && callScript)
            RunPlotScript(27, script, resref, plotGuid, type, flag, owner, value, old);
        if (value)
        {
            int count = plots.GetFlagAssistCount(entry->plotIndex, flag);
            for (int i = 0; i < count; ++i)
            {
                ECBase::ECString tag = plots.GetFlagAssistTag(entry->plotIndex, flag, i);
                if (static_cast<unsigned char>(plots.GetFlagAssistAdvancesPlot(entry->plotIndex, flag, i)))
                {
                    ECBase::ECString g(plots.GetPlotGuid(entry->plotIndex));
                    journal->AddPlotDestination(&tag, &g, true);
                }
                else
                {
                    ECBase::ECString g(plots.GetPlotGuid(entry->plotIndex));
                    journal->RemovePlotDestination(&tag, &g);
                }
            }
        }
        SetStoredFlag(words, flag, value);
    }
    if (value)
    {
        if (type == 2)
        {
            ECBase::ECString story(plots.GetPlotTemplateResRef(entry->plotIndex));
            if (story == journal->GetStoryPlotResRef())
            {
                LocString text = plots.GetFlagJournalText(entry->plotIndex, flag);
                journal->SetStoryText(&text);
            }
        }
        if (value != old)
        {
            ECBase::ECString area(plots.GetFlagAreaLocationTag(entry->plotIndex, flag));
            LocString text = plots.GetFlagJournalText(entry->plotIndex, flag);
            bool normal = true;
            if (type == 12)
            {
                C2DASource *table = g_rules->gdaStore->FindTable(0x74);
                if (table)
                {
                    int count = table->vf14();
                    for (int i = 0; i < count; ++i)
                    {
                        ECBase::ECString s;
                        int n;
                        if (table->GetStringByRowIndex(i, 0x67cf4c46, &s) && resref == s &&
                            (n = 0, table->GetIntByRowIndex(i, 0x9623699d, &n)) && n == flag)
                            normal = false;
                    }
                }
            }
            if (type == 1 || (type == 12 && normal))
            {
                ECBase::ECString parent = plots.GetParentPlot(entry->plotIndex);
                LocString name = plots.GetPlotName(entry->plotIndex);
                ECBase::ECString offer(plots.GetFlagOfferID(entry->plotIndex, flag));
                if (static_cast<ECBase::ECString *>(name.GetText())->empty())
                    name.SetText(resref);
                bool group = parent.empty() || journal->IsInPlotGroups(&parent);
                bool alerted = false;
                bool ends = plots.GetFlagEndsPlot(entry->plotIndex, flag);
                if (!journal->IsInPlotList(resref) && group && type != 12 && (priority == 1 || priority == 0) &&
                    static_cast<unsigned char>(text.HasText()) && !ends)
                {
                    CCParty *party = g_clientExoApp->GetParty();
                    party->notifications.AddUberQuestAlert(&resref, name.GetText(), priority);
                    alerted = true;
                }
                if (group || journal->IsInPlotList(parent))
                {
                    if (static_cast<unsigned char>(text.HasText()))
                    {
                        journal->UpdateEntry(resref, name, text, parent, area, offer, L"", false, true);
                        if (!alerted && !ends && !journal->IsInCompletedPlots(resref))
                        {
                            CCParty *party = g_clientExoApp->GetParty();
                            party->notifications.AddJournalAlert(&resref, name.GetText(), false, 0);
                        }
                    }
                    if (ends)
                    {
                        if (journal->IsInPlotList(resref))
                        {
                            CCParty *party = g_clientExoApp->GetParty();
                            party->notifications.AddJournalAlert(&resref, name.GetText(), group, 0);
                        }
                        journal->CompletePlot(resref, true);
                    }
                }
                else if (static_cast<unsigned char>(text.HasText()))
                {
                    journal->AddEntry(resref, name, text, parent, area, offer);
                }
            }
            else if (IsCodexType(type) && static_cast<unsigned char>(text.HasText()))
            {
                bool notify = !IsTutorialType(type);
                bool uber = priority == 1 || priority == 0;
                journal->UpdateCodexEntry(&resref, flag, &static_cast<const TlkString &>(text), true, notify, uber);
            }
            if (IsTutorialType(type))
            {
                if (g_ClientOptions->attr98.Get())
                    ModuleTutorialControl(g_clientExoApp->GetModule())->AddTutorial(*guid, flag);
                if (HasFlag(guid, flag + 1))
                    SetPlotFlag(guid, flag + 1, true, false, 0xffffffff);
            }
        }
    }
}

static inline void SetPlotFlagStr(PlotManager *self, const ECBase::ECString &guid, int flag, bool value,
                                  bool callScript, unsigned owner)
{
    self->SetPlotFlag(const_cast<ECBase::ECString *>(&guid), flag, value, callScript, owner);
}

// FUNCTION: 0x00760250
void PlotManager::ShowAllCodexEntries()
{
    PlotMap::Cursor cur = plots.First();
    while (cur.second)
    {
        PlotEntry &entry = plots.GetValue(cur);
        if (entry.resourceIndex != 0xffffffff)
        {
            Resources res(resources[entry.resourceIndex]);
            Plots p(res.Data(), res.Size());
            unsigned int entryType = p.GetPlotEntryType(entry.plotIndex);
            if (IsCodexType(entryType))
            {
                unsigned int flagIdx = 0;
                int flagId = p.GetFlagIdByIndex(entry.plotIndex, 0);
                if (flagId != -1)
                {
                    do
                    {
                        const wchar_t *guid = p.GetPlotGuid(entry.plotIndex);
                        SetPlotFlagStr(this, guid, flagId, true, false, 0xffffffff);
                        flagId = p.GetFlagIdByIndex(entry.plotIndex, ++flagIdx);
                    } while (flagId != -1);
                }
            }
        }
        plots.Next(cur);
    }
}
