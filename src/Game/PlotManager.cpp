// The original translation unit of the object 0x0075CB30..0x00760460 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "ECBase/ECStringHashParams.h"
#include "PlotManager.h"
#include <Plots.h>
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Journal.h"
#include "CCParty.h"
#include "CCModule.h"
#include "TutorialControl.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "Gff4/BlockRef.h"
#include "TlkString.h"
#include "ECResMan/NameList.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

typedef DefaultHashMap<ECBase::ECString, PlotEntry> PlotMap;

static __forceinline const ECBase::ECString &PlotKey(PlotMap &map, PlotMap::Cursor &cursor)
{
    return cursor.second ? cursor.first->first : map.name;
}

static __forceinline const wchar_t *ReadStringField3(Gff4::StructReader &reader, const wchar_t *&defaultValue)
{
    Gff4::TemplateView view;
    void *field = reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::TemplateResRef);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, &defaultValue));
}

inline const wchar_t *Plots::GetPlotTemplateResRef(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadStringField3(GetPlotStruct(plotIndex), defaultValue);
}

inline Resources::~Resources()
{
    Release();
}

static __forceinline unsigned int ReadPlotDword(Gff4::StructReader &reader, unsigned int id, unsigned int fallback)
{
    Gff4::TemplateView view;
    void *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadDword(field, &fallback);
}

static __forceinline const wchar_t *ReadPlotString(Gff4::StructReader &reader, unsigned int id, const wchar_t *fallback)
{
    Gff4::TemplateView view;
    void *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, &fallback));
}

static __forceinline bool PlotsHasFlag(Plots &plots, unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    return plots.FindFlagStruct(&reader, plotIndex, flagId)->dataPtr != 0;
}

static __forceinline bool PlotsHasFlagViaReader(Plots &plots, unsigned int plotIndex, int flagId)
{
    bool result = false;
    Gff4::StructReader reader;
    result = plots.FindFlagStruct(&reader, plotIndex, flagId)->dataPtr != 0;
    return result;
}

static __forceinline Plots *AsPlots(PlotManager *self)
{
    return reinterpret_cast<Plots *>(self);
}

static __forceinline unsigned int *FlagWords(PlotEntry &entry)
{
    return reinterpret_cast<unsigned int *>(&entry.a2);
}

static __forceinline TutorialControl *ModuleTutorialControl(CCModule *module)
{
    return module->field_0x498;
}

static __forceinline void AddSaveField(Gff4::Template &t, unsigned int id, unsigned int word)
{
    t.AddField(id, Gff4::FieldType(word));
}

// FUNCTION: 0x0075CB30
bool PlotManager::GetPlotGuidByResRef(void *resRef, void *guidOut)
{
    ECBase::ECString *ref = static_cast<ECBase::ECString *>(resRef);
    ECBase::ECString *out = static_cast<ECBase::ECString *>(guidOut);
    PlotMap::Cursor cur = plots.First();
    while (cur.second)
    {
        int resIdx = plots.GetValue(cur).a0;
        if (resIdx != -1)
        {
            Resources res(resources[resIdx]);
            Plots p(res.Data(), res.Size());
            if (*ref == ECBase::ECString(p.GetPlotTemplateResRef(0)))
            {
                *out = PlotKey(plots, cur);
                return true;
            }
        }
        plots.Next(cur);
    }
    return false;
}

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

template __declspec(noinline) std::vector<ECBase::ECString>::~vector();

template <> __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

static __forceinline void CopyBlockRef(Gff4::BlockRef &dest, const Gff4::BlockRef &src)
{
    Gff4::Block *block = src.block;
    unsigned int offset = src.blockOffset;
    unsigned int type = src.offset;
    dest.block = block;
    dest.blockOffset = offset;
    dest.offset = type;
}

// The dictionary's destructor: the string-map destructor and the hash table's inlined.
template <> __forceinline StringMap<PlotEntry, ECBase::ECString>::~StringMap()
{
}

template <> __forceinline StringMap<ECBase::ECDynArray<unsigned int> *, ECBase::ECString>::~StringMap()
{
}

// FUNCTION: 0x0075CD70
template <> DefaultHashMap<ECBase::ECString, PlotEntry>::~DefaultHashMap()
{
}

// The creature-pool dictionary's copy of the same destructor (CCArea).
template <>
inline __declspec(noinline) DefaultHashMap<ECBase::ECString, ECBase::ECDynArray<unsigned int> *>::~DefaultHashMap()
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
        list.ResizeList(plots.map.size());
        typedef PlotMap::Cursor Cursor;
        Cursor cursor;
        if (plots.map.empty())
        {
            cursor.second = false;
        }
        else
        {
            cursor.first = plots.map.begin();
            cursor.second = true;
        }
        _ReadWriteBarrier();
        while (cursor.second)
        {
            PlotEntry &entry = plots.GetValue(cursor);
            ECBase::ECString name(PlotKey(plots, cursor));
            Gff4::BlockRef element;
            CopyBlockRef(element, *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&Gff4::BlockRef(), index)));
            element.SetStringById(Gff4::FieldId::SavegamePlotGuid, &name);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags1, &entry.a2);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags2, &entry.a3);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags3, &entry.a4);
            element.SetUInt32(Gff4::FieldId::SavegamePlotFlags4, &entry.a5);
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

// FUNCTION: 0x0075D7F0
unsigned int PlotManager::BuildSaveTemplate(void *registry)
{
    Gff4::Template t2(0x524d4c50);
    Gff4::Template t1(0x4e454c50);
    AddSaveField(t1, Gff4::FieldId::SavegamePlotGuid, 0xe);
    AddSaveField(t1, Gff4::FieldId::SavegamePlotFlags1, 4);
    AddSaveField(t1, Gff4::FieldId::SavegamePlotFlags2, 4);
    AddSaveField(t1, Gff4::FieldId::SavegamePlotFlags3, 4);
    AddSaveField(t1, Gff4::FieldId::SavegamePlotFlags4, 4);
    AddSaveField(t2, Gff4::FieldId::SavegamePlotList, ((Gff4::RootedFile *)registry)->AddTemplate(&t1) | 0xc0000000);
    AddSaveField(t2, Gff4::FieldId::SavegameJournalUnreadCodexList, 0x8000000e);
    return ((Gff4::RootedFile *)registry)->AddTemplate(&t2);
}

typedef stdext::hash_map<ECBase::ECString, PlotEntry> PlotEntryTable;
typedef stdext::_Hmap_traits<ECBase::ECString, PlotEntry, PlotEntryTable::key_compare, PlotEntryTable::allocator_type,
                             false>
    PlotEntryTraits;
template <> __forceinline PlotEntryTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <>
__forceinline StringMap<PlotEntry, ECBase::ECString>::StringMap(PlotEntry value)
    : map(Map::key_compare(), Map::allocator_type())
{
    defaultValue = value;
}

// FUNCTION: 0x0075DA30
template <>
DefaultHashMap<ECBase::ECString, PlotEntry>::DefaultHashMap(PlotEntry value)
    : StringMap<PlotEntry, ECBase::ECString>(value)
{
}

// FUNCTION: 0x0075DAC0
PlotManager::PlotManager()
{
}

// FUNCTION: 0x0075DB30
void PlotManager::Clear()
{
    plots.map.clear();
    resources.Clear(false);
}

extern const unsigned int DAT_00AF046C;

extern ECBase::ECString g_emptyString;

typedef std::list<ECBase::ECString>::iterator NameIterator;

template <> inline __declspec(noinline) std::pair<NameIterator, bool>::pair() : first(), second()
{
}

template <> inline __declspec(noinline) ECBase::ECString *ECBase::ECList<ECBase::ECString>::GetFirst(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = this->begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> inline __declspec(noinline) ECBase::ECString *ECBase::ECList<ECBase::ECString>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == this->end())
            cursor->second = false;
        else
            return &*cursor->first;
    }
    return &defaultValue;
}

static __forceinline unsigned int PlotCount(Plots &plots)
{
    __declspec(align(8)) Gff4::StructReader root;
    reinterpret_cast<Gff4::ImageView &>(plots).GetRootStructReader(&root);
    __declspec(align(8)) Gff4::TemplateView view;
    Gff4::Field *field = root.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::PlotPlots);
    if (!field)
        return 0;
    int offset;
    memcpy(&offset, root.dataPtr + field->offset, sizeof(offset));
    if (offset == -1)
        return 0;
    const Gff4::ImageHeader *image = root.image;
    const int dataBase = image->dataBase;
    const char *list = reinterpret_cast<const char *>(image) + dataBase + offset;
    unsigned count = 0;
    if (list)
        memcpy(&count, list, sizeof(count));
    return count;
}

static __forceinline unsigned int ReadPlotWordRef(Gff4::StructReader &plot, unsigned id, unsigned &fallback)
{
    __declspec(align(8)) Gff4::TemplateView view;
    Gff4::Field *field = plot.GetTemplateView(&view)->FindFieldById(id);
    return plot.ReadDword(field, &fallback);
}

static __forceinline const wchar_t *ReadPlotStringRef(Gff4::StructReader &plot, unsigned id, unsigned &fallback)
{
    __declspec(align(8)) Gff4::TemplateView view;
    Gff4::Field *field = plot.GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(plot.ReadStringPtr(field, &fallback));
}

static __forceinline unsigned int PlotWord(Plots &plots, unsigned index, unsigned id, unsigned &fallback)
{
    return ReadPlotWordRef(plots.GetPlotStruct(index), id, fallback);
}

static __forceinline const wchar_t *PlotString(Plots &plots, unsigned index, unsigned id, unsigned &fallback)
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
            ECBase::ECString guid(PlotString(image, index, Gff4::FieldId::PlotGuid, (defaultValue = 0)));
            if (plots.HasKey(guid))
            {
                ECBase::ECString filename(PlotString(image, index, Gff4::FieldId::TemplateResRef, (defaultValue = 0)));
                filename.append(L".plo");
                if (!filename.EqualsNoCase(name))
                    continue;
            }
            // PlotEntry: a0 = resource index, a1 = plot index, a2..a5 = the four 32-bit flag words.
            entry.a0 = resourceIndex;
            entry.a1 = index;
            entry.a2 = PlotWord(image, index, Gff4::FieldId::PlotFlags1, defaultValue = 0);
            entry.a3 = PlotWord(image, index, Gff4::FieldId::PlotFlags2, defaultValue = 0);
            entry.a4 = PlotWord(image, index, Gff4::FieldId::PlotFlags3, defaultValue = 0);
            entry.a5 = PlotWord(image, index, Gff4::FieldId::PlotFlags4, defaultValue = 0);
            plots.map[guid] = entry;
            unsigned type = PlotWord(image, index, Gff4::FieldId::PlotEntryType, defaultValue = 0);
            Plots *plotOps = AsPlots(this);
            if (plotOps->IsCodexType(type) && journal)
            {
                ECBase::ECString entryName(PlotString(image, index, Gff4::FieldId::TemplateResRef, (defaultValue = 0)));
                LocString text = image.GetPlotName(index);
                journal->AddCodexEntry(type, entryName, static_cast<const TlkString &>(text));
            }
            if (plotOps->IsPlotGroupType(type) && journal)
            {
                unsigned groupDefault;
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

static __forceinline unsigned int GetDwordOrZero(Gff4::BlockRef &item, unsigned int id)
{
    unsigned int zero = 0;
    return item.GetRawDword(id, &zero);
}

// PlotEntry: a0 = resource index, a1 = plot index, a2..a5 = the four 32-bit flag words.
static __forceinline void ReadPlotFlags(PlotEntry &entry, Gff4::BlockRef &item)
{
    entry.a2 = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags1);
    entry.a3 = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags2);
    entry.a4 = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags3);
    entry.a5 = GetDwordOrZero(item, Gff4::FieldId::SavegamePlotFlags4);
}

// FUNCTION: 0x0075E300
void PlotManager::Load(void *saveStruct)
{
    Gff4::BlockRef *save = static_cast<Gff4::BlockRef *>(saveStruct);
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
            Gff4::BlockRef *__restrict element = static_cast<Gff4::BlockRef *>(list.GetStructListElement(&temp, i));
            Gff4::BlockRef item = *element;
            if (item.block)
            {
                void *const empty = 0;
                ECBase::ECString key = item.GetStringById(Gff4::FieldId::SavegamePlotGuid,
                                                          *reinterpret_cast<const ECBase::ECString *>(&empty));
                if (!plots.map.empty() && plots.map.find(key) != plots.map.end())
                {
                    ReadPlotFlags(*plots.FindOrDefault(key), item);
                }
                else
                {
                    PlotEntry entry;
                    entry.a1 = -1;
                    entry.a0 = -1;
                    ReadPlotFlags(entry, item);
                    plots.map[key] = entry;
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
            if (entry.a0 != -1)
            {
                Resources res(resources[entry.a0]);
                Plots p(res.Data(), res.Size());
                Plots *plotOps = AsPlots(this);
                if (plotOps->IsCodexType(p.GetPlotEntryType(entry.a1)))
                {
                    ECBase::ECString name(p.GetPlotTemplateResRef(entry.a1));
                    for (int flag = 0; flag < 128; ++flag)
                    {
                        bool set = plotOps->GetStoredFlag(FlagWords(entry), flag);
                        if (set)
                        {
                            LocString text = p.GetFlagJournalText(entry.a1, flag);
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
void *PlotManager::FindPlot(void *key)
{
    ECBase::ECString *k = static_cast<ECBase::ECString *>(key);
    stdext::hash_map<ECBase::ECString, PlotEntry> &plotMap = plots.map;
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
        if (entry->a0 != -1)
        {
            Resources res(resources[entry->a0]);
            Plots p(res.Data(), res.Size());
            if (*k == p.GetPlotTemplateResRef(entry->a1))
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
bool PlotManager::GetPlotFlag(void *guid, int flag, char runScript, int owner)
{
    PlotEntry *entry = static_cast<PlotEntry *>(FindPlot(guid));
    if (entry)
    {
        Plots *plotOps = AsPlots(this);
        unsigned int idx = static_cast<unsigned int>(entry->a0);
        if (idx == 0xffffffff)
            return plotOps->GetStoredFlag(FlagWords(*entry), flag);
        Resources res(resources[idx]);
        Plots pl(res.Data(), res.Size());
        const wchar_t *script = pl.GetPlotScript(entry->a1);
        const wchar_t *tmpl = pl.GetPlotTemplateResRef(entry->a1);
        const wchar_t *guidStr = pl.GetPlotGuid(entry->a1);
        int entryType = pl.GetPlotEntryType(entry->a1);
        if (flag > 0x7f)
        {
            if (script && *script)
            {
                return plotOps->RunPlotScript(0x1c, script, tmpl, guidStr, entryType, flag, owner, 0, 0);
            }
        }
        else
        {
            if (script && *script && runScript)
            {
                plotOps->RunPlotScript(0x1c, script, tmpl, guidStr, entryType, flag, owner, 0, 0);
            }
            return plotOps->GetStoredFlag(FlagWords(*entry), flag);
        }
    }
    return false;
}

// FUNCTION: 0x0075ED50
LocString PlotManager::GetPlotName(void *plotGuid)
{
    LocString name;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        name = plots.GetPlotName(plot->a1);
    }
    return name;
}

// FUNCTION: 0x0075EE60
LocString PlotManager::GetRootPlotName(void *guid)
{
    LocString name;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(guid));
    while (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources resource(resources[plot->a0]);
        Plots plots(resource.Data(), resource.Size());
        unsigned int plotIndex = static_cast<unsigned int>(plot->a1);
        if (ReadPlotDword(plots.GetPlotStruct(plotIndex), Gff4::FieldId::PlotEntryType, 0) != 0xe)
        {
            plots.GetPlotName(plot->a1).CopyTo(&name);
        }
        ECBase::ECString parent = plots.GetParentPlot(plot->a1);
        plot = static_cast<PlotEntry *>(FindPlot(&parent));
    }
    return name;
}

// FUNCTION: 0x0075F070
ECBase::ECString PlotManager::GetPlotResRef(void *plotGuid)
{
    ECBase::ECString resRef;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        resRef.Assign(plots.GetPlotTemplateResRef(plot->a1));
    }
    return resRef;
}

// FUNCTION: 0x0075F160
ECBase::ECString PlotManager::GetRootPlotResRef(void *guid)
{
    ECBase::ECString result;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(guid));
    while (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources resource(resources[plot->a0]);
        Plots plots(resource.Data(), resource.Size());
        unsigned int plotIndex = static_cast<unsigned int>(plot->a1);
        if (ReadPlotDword(plots.GetPlotStruct(plotIndex), Gff4::FieldId::PlotEntryType, 0) != 0xe)
        {
            int index2 = plot->a1;
            result.Assign(ReadPlotString(plots.GetPlotStruct(index2), Gff4::FieldId::TemplateResRef, 0));
        }
        ECBase::ECString parent = plots.GetParentPlot(plot->a1);
        plot = static_cast<PlotEntry *>(FindPlot(&parent));
    }
    return result;
}

// FUNCTION: 0x0075F350
bool PlotManager::GetPlotAllowPausing(void *plotGuid)
{
    bool result = false;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetPlotAllowPausing(plot->a1);
    }
    return result;
}

// FUNCTION: 0x0075F420
ECBase::ECString PlotManager::GetFlagName(void *plotGuid, int flagId)
{
    ECBase::ECString ret;
    PlotEntry *p = static_cast<PlotEntry *>(FindPlot(plotGuid));
    unsigned int index;
    if (p != 0 && (index = static_cast<unsigned int>(p->a0)) != 0xffffffff)
    {
        Resources local(resources[index]);
        ret.Assign(Plots(local.Data(), local.Size()).GetFlagName(p->a1, flagId));
    }
    return ret;
}

// FUNCTION: 0x0075F520
LocString PlotManager::GetFlagJournalText(void *plotGuid, int flagId)
{
    LocString text;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        text = plots.GetFlagJournalText(plot->a1, flagId);
    }
    return text;
}

// FUNCTION: 0x0075F640
bool PlotManager::HasFlag(void *plotGuid, int flag)
{
    bool result = false;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = PlotsHasFlag(plots, plot->a1, flag);
    }
    return result;
}

// FUNCTION: 0x0075F710
int PlotManager::GetFlagRewardId(void *plotGuid, int flag)
{
    int result = 0;
    PlotEntry *plot = static_cast<PlotEntry *>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff)
    {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetFlagReward(plot->a1, flag);
    }
    return result;
}

// FUNCTION: 0x0075F7E0
void PlotManager::SetPlotFlag(void *guid, int flag, bool value, bool callScript, unsigned owner)
{
    bool old;
    Journal *journal = g_clientExoApp->GetJournal();
    PlotEntry *entry = static_cast<PlotEntry *>(FindPlot(guid));
    if (!entry || static_cast<unsigned int>(entry->a0) == 0xffffffff)
        return;
    unsigned int index = static_cast<unsigned int>(entry->a0);
    Resources resource(resources[index]);
    Plots plots(resource.Data(), resource.Size());
    if (!PlotsHasFlagViaReader(plots, entry->a1, flag))
        return;
    const wchar_t *script = plots.GetPlotScript(entry->a1);
    const wchar_t *plotGuid = plots.GetPlotGuid(entry->a1);
    ECBase::ECString resref(plots.GetPlotTemplateResRef(entry->a1));
    int type = plots.GetPlotEntryType(entry->a1);
    int priority = plots.GetPlotPriority(entry->a1);
    Plots *plotOps = AsPlots(this);
    unsigned int *words = FlagWords(*entry);
    old = plotOps->GetStoredFlag(words, flag);
    if (flag > 127)
    {
        if (script && *script)
            plotOps->RunPlotScript(27, script, resref, plotGuid, type, flag, owner, value, 0);
    }
    else
    {
        if (script && *script && callScript)
            plotOps->RunPlotScript(27, script, resref, plotGuid, type, flag, owner, value, old);
        if (value)
        {
            int count = plots.GetFlagAssistCount(entry->a1, flag);
            for (int i = 0; i < count; ++i)
            {
                ECBase::ECString tag = plots.GetFlagAssistTag(entry->a1, flag, i);
                if (static_cast<unsigned char>(plots.GetFlagAssistAdvancesPlot(entry->a1, flag, i)))
                {
                    ECBase::ECString g(plots.GetPlotGuid(entry->a1));
                    journal->AddPlotDestination(&tag, &g, true);
                }
                else
                {
                    ECBase::ECString g(plots.GetPlotGuid(entry->a1));
                    journal->RemovePlotDestination(&tag, &g);
                }
            }
        }
        plotOps->SetStoredFlag(words, flag, value);
    }
    if (value)
    {
        if (type == 2)
        {
            ECBase::ECString story(plots.GetPlotTemplateResRef(entry->a1));
            if (story == journal->GetStoryPlotResRef())
            {
                LocString text = plots.GetFlagJournalText(entry->a1, flag);
                journal->SetStoryText(&text);
            }
        }
        if (value != old)
        {
            ECBase::ECString area(static_cast<const wchar_t *>(plots.GetFlagAreaLocationTag(entry->a1, flag)));
            LocString text = plots.GetFlagJournalText(entry->a1, flag);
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
                ECBase::ECString parent = plots.GetParentPlot(entry->a1);
                LocString name = plots.GetPlotName(entry->a1);
                ECBase::ECString offer(static_cast<const wchar_t *>(plots.GetFlagOfferID(entry->a1, flag)));
                if (static_cast<ECBase::ECString *>(name.GetText())->empty())
                    name.SetText(resref);
                bool group = parent.empty() || journal->IsInPlotGroups(&parent);
                bool alerted = false;
                bool ends = plots.GetFlagEndsPlot(entry->a1, flag);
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
                            party->notifications.AddJournalAlert((unsigned int)&resref, (unsigned int)name.GetText(),
                                                                 false, 0);
                        }
                    }
                    if (ends)
                    {
                        if (journal->IsInPlotList(resref))
                        {
                            CCParty *party = g_clientExoApp->GetParty();
                            party->notifications.AddJournalAlert((unsigned int)&resref, (unsigned int)name.GetText(),
                                                                 group, 0);
                        }
                        journal->CompletePlot(resref, true);
                    }
                }
                else if (static_cast<unsigned char>(text.HasText()))
                {
                    journal->AddEntry(resref, name, text, parent, area, offer);
                }
            }
            else if (plotOps->IsCodexType(type) && static_cast<unsigned char>(text.HasText()))
            {
                bool notify = !plotOps->IsTutorialType(type);
                bool uber = priority == 1 || priority == 0;
                journal->UpdateCodexEntry(&resref, flag, &static_cast<const TlkString &>(text), true, notify, uber);
            }
            if (plotOps->IsTutorialType(type))
            {
                if (g_ClientOptions->attr98.Get())
                    ModuleTutorialControl(g_clientExoApp->GetModule())
                        ->AddTutorial(*static_cast<ECBase::ECString *>(guid), flag);
                if (HasFlag(guid, flag + 1))
                    SetPlotFlag(guid, flag + 1, true, false, 0xffffffff);
            }
        }
    }
}

__declspec(noinline) inline void *Gff4::StructReader::ReadStringPtr(void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        int *p = *(int **)GetQword_0x0(buf);
        int *base = (int *)(p[6] + (int)p);
        int offset = (int)dataPtr + ((int *)field)[2] - (int)base;
        return Gff4::ReadStringPtrAt(base, offset);
    }
    return *(void **)defaultValue;
}

static __forceinline unsigned int ReadPlotDwordPlain(Gff4::StructReader &reader, unsigned int id,
                                                     unsigned int *defaultValue)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadDword(field, defaultValue);
}

static __forceinline const wchar_t *ReadPlotStringPlain(Gff4::StructReader &reader, unsigned int id,
                                                        const wchar_t **defaultValue)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, defaultValue));
}

inline unsigned int Plots::GetPlotEntryType(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    return ReadPlotDwordPlain(GetPlotStruct(plotIndex), Gff4::FieldId::PlotEntryType, &defaultValue);
}

inline const wchar_t *Plots::GetPlotGuid(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    return ReadPlotStringPlain(GetPlotStruct(plotIndex), Gff4::FieldId::PlotGuid, &defaultValue);
}

static __forceinline void SetPlotFlagStr(PlotManager *self, const ECBase::ECString &guid, int flag, bool value,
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
        if (static_cast<unsigned int>(entry.a0) != 0xffffffff)
        {
            Resources res(resources[entry.a0]);
            Plots p(res.Data(), res.Size());
            unsigned int entryType = p.GetPlotEntryType(entry.a1);
            if (AsPlots(this)->IsCodexType(entryType))
            {
                unsigned int flagIdx = 0;
                int flagId = p.GetFlagIdByIndex(entry.a1, 0);
                if (flagId != -1)
                {
                    do
                    {
                        const wchar_t *guid = p.GetPlotGuid(entry.a1);
                        SetPlotFlagStr(this, guid, flagId, true, false, 0xffffffff);
                        flagId = p.GetFlagIdByIndex(entry.a1, ++flagIdx);
                    } while (flagId != -1);
                }
            }
        }
        plots.Next(cur);
    }
}

// FUNCTION: 0x0075D700 ECBase::ECDynArray<Resources>::Clear
