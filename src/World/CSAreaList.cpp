#include "ECBase/ECString.h"
#include "CSAreaList.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CVirtualMachine.h"
#include "SaveGame.h"
#include "Gff4/Block.h"
#include "Gff4/BlockRef.h"
#include "M2DA.h"
#include "ECResMan/NameList.h"
#include "ECResMan/ResMan.h"
#include <string.h>

// The generic ECDynArray<T>::s_default definition instantiates ECDynArray<ECBase::ECString>::s_default for the program.
namespace ECBase
{
template <class T> T ECDynArray<T>::s_default;
} // namespace ECBase

// Keep the engine string vector destructor as an out-of-line call.
template <> std::vector<ECBase::ECString>::~vector();

extern ECBase::ECString g_emptyString;

struct WideString : ECBase::ECString
{
    __forceinline WideString(const wchar_t *s) : ECBase::ECString(s)
    {
    }
    __forceinline ~WideString()
    {
    }
};
struct StackString : ECBase::ECString
{
    wchar_t stackBuffer[0];
    __forceinline StackString()
    {
    }
    __forceinline ~StackString()
    {
    }
    using ECBase::ECString::operator=;
};
template <class T> struct VectorAccess : std::vector<T>
{
    static __forceinline bool HasEntries(std::vector<T> &v)
    {
        T *std::vector<T>::*first = &VectorAccess::_Myfirst;
        T *std::vector<T>::*last = &VectorAccess::_Mylast;
        return v.*first && (v.*last - v.*first);
    }
};
// From src/World/0x006FA480_CSAreaList_RunPRCScripts.cpp
// FUNCTION: 0x006FA480
void CSAreaList::RunPRCScripts()
{
    int count = prcScripts.size();
    int controlled = -1;
    if (g_clientExoApp != 0)
    {
        controlled = g_clientExoApp->GetControlledCreatureId();
    }
    for (unsigned i = 0; (int)i < count; ++i)
    {
        ECBase::ECString *s;
        if (i < (unsigned)prcScripts.size())
        {
            s = (ECBase::ECString *)&prcScripts.RawFirst()[i];
        }
        else
        {
            s = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        }
        g_pVirtualMachine->RunScript(s, controlled, 1, 0x50);
    }
}

// From src/World/0x006FA5C0_CSAreaList_WriteNextAreaToSave.cpp
// FUNCTION: 0x006FA5C0
int CSAreaList::WriteNextAreaToSave()
{
    if (buildCursor < (int)entries.size())
    {
        unsigned idx = buildCursor;
        CSAreaList::Entry *e;
        if (idx < (unsigned)entries.size())
        {
            e = &entries.RawFirst()[idx];
        }
        else
        {
            e = &ECBase::ECDynArray<CSAreaList::Entry>::s_default;
        }
        CCArea *area = g_clientExoApp->GetAreaById(e->id);
        buildCursor = buildCursor + 1;
        if (area != 0)
        {
            area->WriteToSave();
            return 1;
        }
    }
    return 0;
}

// From src/World/0x006FA660_CSAreaList_RestoreStateOnAreas.cpp
// FUNCTION: 0x006FA660
void CSAreaList::RestoreStateOnAreas()
{
    unsigned i = 0;
    unsigned off = 0;
    for (; i < (unsigned)entries.size(); ++i, off += 0x48)
    {
        CSAreaList::Entry *e;
        if (i < (unsigned)entries.size())
        {
            e = (CSAreaList::Entry *)((char *)entries.RawFirst() + off);
        }
        else
        {
            e = &ECBase::ECDynArray<CSAreaList::Entry>::s_default;
        }
        CCArea *area = g_clientExoApp->GetAreaById(e->id);
        if (area != 0)
        {
            area->RestoreStateOnObjects();
        }
    }
}

// From src/World/0x006FA700_CSAreaList_UpdateStep.cpp
// FUNCTION: 0x006FA700
int CSAreaList::UpdateStep()
{
    if (prcScriptsRan == 0)
    {
        RunPRCScripts();
        prcScriptsRan = 1;
    }
    int count = entries.size();
    int index = updateCursor;
    if (index < count && index >= 0)
    {
        CClientExoApp *app = g_clientExoApp;
        CSAreaList::Entry *e = (CSAreaList::Entry *)entries.At(index);
        CCArea *area = (CCArea *)app->GetAreaById(e->id);
        if (area != 0)
        {
            area->UpdateTimerAndEffects();
        }
        updateCursor = updateCursor + 1;
        return 1;
    }
    updateCursor = 0;
    return 0;
}

// From src/World/0x006FA790_CSAreaList_GetAreaById.cpp
// FUNCTION: 0x006FA790
CCArea *CSAreaList::GetAreaById(unsigned areaId)
{
    char key[8];
    memcpy(key, &areaId, sizeof(areaId));
    unsigned keyId;
    memcpy(&keyId, key, sizeof(keyId));
    CClientExoApp *app = g_clientExoApp;
    for (unsigned i = 0; i < entries.size(); ++i)
    {
        // At performs a checked lookup even when its result is discarded.
        (void)&entries[i];
        if (entries[i].id == keyId)
        {
            CCArea *area = reinterpret_cast<CCArea *>(app->GetAreaById(entries[i].id));
            if (area)
            {
                return area;
            }
        }
    }
    return 0;
}

// From src/World/0x006FA8B0_CSAreaList_GetAreaByIndex.cpp
// FUNCTION: 0x006FA8B0
void *CSAreaList::GetAreaByIndex(int index)
{
    CClientExoApp *app = g_clientExoApp;
    if (index >= 0)
    {
        if (index < (int)entries.size())
        {
            CSAreaList::Entry *e = (CSAreaList::Entry *)entries.At(index);
            return (void *)app->GetAreaById(e->id);
        }
    }
    return 0;
}

// From src/World/0x006FA910_CSAreaList_FindArea.cpp
// FUNCTION: 0x006FA910
unsigned CSAreaList::FindArea(ECBase::ECString *param)
{
    CClientExoApp *app = g_clientExoApp;
    ECBase::ECString name;
    unsigned i = 0;
    ECBase::ECString key = ((ECBase::ECString &)param->ToIdentifier()).ToUpperAscii();
    int off = 0;
    for (; i < (unsigned)entries.size();)
    {
        Entry *e;
        // the array's first word as a plain load (+4 of the vector; a member or
        // accessor read allocates registers differently)
        if (i < (unsigned)entries.size())
            e = (Entry *)((char *)((Entry **)&entries)[1] + off);
        else
            e = &ECBase::ECDynArray<Entry>::s_default;
        unsigned area = (unsigned)app->GetAreaById(e->id);
        if (area)
        {
            CCArea *found = (CCArea *)area;
            ECBase::ECString *source = &found->tag;
            ((ECBase::ECString &)name).operator=(*source);
            if (((ECBase::ECString &)name.ToUpperAscii()) == (const ECBase::ECString &)key)
                return area;
        }
        ++i;
        off += 0x48;
    }
    return 0;
}

// From src/World/0x006FAAF0_CSAreaList_FindAreaIndexById.cpp
// FUNCTION: 0x006FAAF0
int CSAreaList::FindAreaIndexById(unsigned areaId)
{
    for (unsigned i = 0; i < entries.size(); ++i)
    {
        if (entries[i].id == areaId)
            return i;
    }
    return -1;
}

// From src/World/0x006FABB0_CSAreaList_LoadAreas.cpp
// FUNCTION: 0x006FABB0
int CSAreaList::LoadAreas()
{
    int count = entries.size();
    int cursor = buildCursor;
    if (cursor >= count)
    {
        return 1;
    }
    ECBase::ECDynArray<Entry> &arr = entries;
    unsigned idx = cursor;
    Entry *e = idx < (unsigned)entries.size() ? &((Entry **)&arr)[1][idx] : &ECBase::ECDynArray<Entry>::s_default;
    unsigned id = e->id;
    unsigned defaultId;
    (volatile unsigned &)defaultId = id;
    idx = buildCursor;
    e = idx < (unsigned)entries.size() ? &((Entry **)&arr)[1][idx] : &ECBase::ECDynArray<Entry>::s_default;
    ECBase::ECString name(e->ref.ToCString());
    SaveGame *save = g_clientExoApp->saveGame;
    Gff4::BlockRef block = save->GetAreaStruct(name, false);
    if (block.block != 0)
    {
        id = block.GetRawDword(0x17, defaultId);
    }
    CCArea *area = (CCArea *)g_clientExoApp->GetAreaById(id);
    if (area != 0)
    {
        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, L"CSAreaList::LoadAreas() Trying to load an already loaded area! %i", id);
        return 0x12;
    }
    area = new CCArea(reinterpret_cast<CResRef &>(((Entry *)entries.At(buildCursor))->ref), 0, id);
    if (!area)
        return 0x12;
    if (!area->Load())
    {
        delete area;
        return 0x12;
    }
    int v = area->CGameObject_data.Get();
    *(int *)reinterpret_cast<ECBase::ECDynArray<Entry> &>(entries).At(buildCursor) = v;
    ++buildCursor;
    return 0;
}

// From src/World/0x006FB3A0_CSAreaList_PrepareSaveStructs.cpp
// A generic list element resolved to the struct it references, as
// BlockRef::ResolveStruct (0x00642D10) does; inline at its first use below.
static __forceinline void ResolveListElement(Gff4::RefOut &generic, Gff4::BlockRef &result)
{
    Gff4::BlockRef &element = reinterpret_cast<Gff4::BlockRef &>(generic);
    Gff4::Block *child = 0;
    unsigned int flags, value;
    if (element.block->FindChild(element.blockOffset + 4, &child) &&
        (static_cast<unsigned char>(*element.ReadDword(&flags) >> 30) & 1))
    {
        unsigned int type = (*element.ReadDword(&value) &= 0xbfffffff);
        result.block = child;
        result.offset = type;
    }
    else
    {
        result.block = 0;
        result.offset = 0;
    }
}

// The three words of a struct reference (a resolved Handle or a list element
// written through its out pointer), copied into a BlockRef.
static __forceinline void CopyRef(Gff4::BlockRef &to, const void *from)
{
    const Gff4::BlockRef &source = *static_cast<const Gff4::BlockRef *>(from);
    Gff4::Block *block = source.block;
    unsigned int blockOffset = source.blockOffset;
    unsigned int offset = source.offset;
    to.block = block;
    to.blockOffset = blockOffset;
    to.offset = offset;
}

#pragma inline_depth(255)
// FUNCTION: 0x006FB3A0
void CSAreaList::PrepareSaveStructs()
{
    using ECBase::ECString;
    using Gff4::BlockRef;
    buildCursor = 0;
    SaveGame *saveGame = g_clientExoApp->saveGame;
    BlockRef root = saveGame->GetRootStruct();
    BlockRef genericList;
    root.GetGenericListField(&genericList, 0x3e81);
    BlockRef structList;
    root.GetStructListField(&structList, 0x3e81);
    ECBase::ECDynArray<ECString> saved(0);
    ECBase::ECDynArray<ECString> added(0);
    for (unsigned i = 0, offset = 0; i < entries.size(); ++i, offset += sizeof(Entry))
    {
        Entry *entry = i < entries.size()
                           ? reinterpret_cast<Entry *>(reinterpret_cast<char *>(((Entry **)&entries)[1]) + offset)
                           : &ECBase::ECDynArray<Entry>::s_default;
        CCArea *area = g_clientExoApp->GetAreaById(entry->id);
        if (area)
        {
            ECString name(area->GetResRef().ToCString());
            SaveGame *currentSave = g_clientExoApp->saveGame;
            if (currentSave->GetAreaStruct(name, false).block)
                saved.push_back(name);
            else
                added.push_back(name);
        }
    }

    unsigned savedCount = saved.size();
    unsigned addedCount = added.size();
    for (unsigned i = 0; i < savedCount; ++i)
    {
        ECString name(i < saved.size() ? saved[i] : ECBase::ECDynArray<ECString>::s_default);
        if (genericList.block)
        {
            unsigned j = 0;
            if (j < genericList.GetListCount())
            {
                BlockRef record;
                record.blockOffset = 0;
                do
                {
                    Gff4::RefOut element = genericList.GetGenericListElement(j);
                    ResolveListElement(element, record);
                    if (record.block && name == record.GetWideStringPointer(1, static_cast<const wchar_t *>(0)))
                    {
                        genericList.RemoveListElement(j);
                        --j;
                    }
                } while (++j < genericList.GetListCount());
            }
        }
        else if (structList.block)
        {
            for (unsigned j = 0; j < structList.GetListCount(); ++j)
            {
                BlockRef record;
                structList.GetStructListElement(&record, j);
                if (record.block && name == record.GetWideStringPointer(1, static_cast<const wchar_t *>(0)))
                {
                    structList.RemoveListElement(j);
                    --j;
                }
            }
        }
    }

    unsigned start = 0;
    if (genericList.block)
    {
        start = genericList.GetListCount();
        genericList.ResizeList(genericList.GetListCount() + addedCount + savedCount);
    }
    else if (structList.block)
    {
        start = structList.GetListCount();
        structList.ResizeList(structList.GetListCount() + addedCount + savedCount);
    }
    for (unsigned i = 0, offset = 0; i < entries.size(); ++i, offset += sizeof(Entry))
    {
        Entry *entry = i < entries.size()
                           ? reinterpret_cast<Entry *>(reinterpret_cast<char *>(((Entry **)&entries)[1]) + offset)
                           : &ECBase::ECDynArray<Entry>::s_default;
        CCArea *area = g_clientExoApp->GetAreaById(entry->id);
        if (area)
        {
            BlockRef record(0, 0, 0);
            if (genericList.block)
            {
                Gff4::RefOut generic = genericList.GetGenericListElement(start + i);
                BlockRef &element = reinterpret_cast<BlockRef &>(generic);
                element.NewStructBlock(reinterpret_cast<unsigned int>(SaveGame::s_areaTemplate));
                Gff4::Handle handle;
                CopyRef(record, element.ResolveStruct(&handle));
            }
            else if (structList.block)
            {
                BlockRef listed;
                CopyRef(record, structList.GetStructListElement(&listed, start + i));
            }
            ECString name(area->GetResRef().ToCString());
            const wchar_t *text = name.c_str();
            record.SetWideString(1, &text);
        }
    }
}

// From src/World/0x006FBA00_CSAreaList_CollectPRCScripts.cpp
// FUNCTION: 0x006FBA00
int CSAreaList::CollectPRCScripts()
{
    ECResMan::NameList names((ECBase::ECString()));
    M2DA parts(L"PRCSCR_");
    {
        ECBase::ECString gda(L"GDA");
        ECBase::ECString empty(L"");
        ECResMan::Manager()->ListNames(&names, &empty, &gda, 0, &g_emptyString);
    }

    int added = parts.AddMatchingParts(&names, false);
    if (added == 0)
        goto finished;
    {
        int count = parts.rowCount;
        int col1 = parts.M2DA::FindColumn(0xf41e4134);
        int col2 = parts.M2DA::FindColumn(0xf333fe09);
        ECBase::ECString module;
        ECBase::ECString area(GetResRef().ToCString());
        ECBase::ECString script;
        for (int i = 0; i < count; ++i)
        {
            if (parts.M2DA::GetStringByIndices(i, col1, &module) &&
                (((ECBase::ECString *)&module)->EqualsNoCase(L"any") == true ||
                 ((ECBase::ECString *)&module)->EqualsNoCase((ECBase::ECString *)&area) == true) &&
                parts.M2DA::GetStringByIndices(i, col2, &script) == true)
            {
                if (((ECBase::ECString *)&script)->EqualsNoCase(L"mem000_additem") &&
                    !((ECBase::ECString *)&g_clientExoApp->GetModule()->ForScript_GetName())
                         ->EqualsNoCase(L"Single Player"))
                    continue;
                else
                    prcScripts.push_back(script);
            }
        }
    }
finished:
    return prcScripts.size();
}

// From src/World/0x006FBE50_CSAreaList_CSAreaList.cpp
// FUNCTION: 0x006FBE50
CSAreaList::CSAreaList(ResRef name)
    : CResLST(&name), entries(0), updateCursor(0), buildCursor(0), prcScripts(0), prcScriptsRan(false)
{
}

// From src/World/0x006FBEE0_CSAreaList_CSAreaList.cpp
#pragma inline_depth(255)
// FUNCTION: 0x006FBEE0
CSAreaList::~CSAreaList()
{
    CClientExoApp *app = g_clientExoApp;
    for (unsigned i = 0; i < entries.size(); ++i)
    {
        CCArea *area = (CCArea *)app->GetAreaById(entries[i].id);
        if (area)
        {
            area->DestroyContents();
            delete area;
        }
    }
    entries.resize(0);
}

// From src/World/0x006FBFF0_CSAreaList_ReadAreas.cpp
// FUNCTION: 0x006FBFF0
int CSAreaList::ReadAreas(void *)
{
    unsigned element;
    int ok;
    unsigned root;
    Entry entry;
    struct
    {
        unsigned root;
        char label[16];
    } list;

    CollectPRCScripts();
    std::vector<Entry> &e = entries;
    if (VectorAccess<Entry>::HasEntries(e))
    {
        typedef void (std::vector<Entry>::*HeaderResize)(unsigned);
        typedef void (std::vector<Entry>::*CallerResize)(unsigned);
        (e.*reinterpret_cast<CallerResize>(static_cast<HeaderResize>(&std::vector<Entry>::resize)))(0);
    }

    void *loaded = unk5C;
    if (loaded)
    {
        GetRootStruct(&root);
        if (GetList(&list, &root, "Area_List"))
        {
            int count = GetListCount(&list);
            for (int i = 0; i < count; ++i)
            {
                GetListElement(&element, &list, i);
                entry.id = ReadFieldDWORD(&element, "Area_ID", &ok, -1);
                CResRef *ref = (CResRef *)&entry.ref;
                ref->CopyLowered((const CResRef &)ReadFieldCResRef(&element, "Area_Name", &ok, CResRef("")));
                if (ok)
                    e.push_back(entry);
            }
        }
    }
    else
    {
        ECResMan::NameList names((ECBase::ECString()));
        ECResMan::Manager()->ListNames(&names, &g_clientExoApp->BuildModuleFolder(WideString(L"OVERRIDE"), 0),
                                       &WideString(L"are"), 0, &g_emptyString);
        if (!names.size())
            return 0;

        entry.id = -1;
        StackString name;
        while (names.size())
        {
            name = names.PopFront();
            name = name.CheckedSubstring(0u, name.rfind(L'.'));
            ((CResRef *)&entry.ref)->SetFromWString(name);
            e.push_back(entry);
        }
    }

    updateCursor = 0;
    buildCursor = 0;
    return 1;
}
