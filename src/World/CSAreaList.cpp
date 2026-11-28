#include "ECBase/ECString.h"
#include "CSAreaList.h"
#include <string.h>

// Keep the engine string vector destructor as an out-of-line call.
template <> std::vector<ECBase::ECString>::~vector();
namespace SmartData
{
class Attribute
{
  public:
    int Get();
};
} // namespace SmartData
class CCArea
{
  public:
    virtual ~CCArea();
    SmartData::Attribute attr;
    char pad5[0x7b];
    ResRef resRef;
    char padC1[0x180 - 0xc1];
    ECBase::ECString name;
    char pad19C[0x6e8 - 0x19c];
    CCArea(ResRef, int, unsigned);
    int Load();
    void WriteToSave();
    void RestoreStateOnObjects();
    int UpdateTimerAndEffects();
    void DestroyContents();
    __forceinline ResRef GetResRef() const
    {
        return resRef;
    }
};
namespace Gff4
{
class Block
{
  public:
    bool FindChild(unsigned, Block **);
};

struct Handle;
class BlockRef
{
  public:
    Block *block;
    unsigned blockOffset;
    __forceinline BlockRef()
    {
    }
    __declspec(noalias) unsigned GetRawDword(unsigned, unsigned *);
    Handle GetGenericListField(unsigned);
    Handle GetStructListField(unsigned);
    BlockRef GetGenericListElement(unsigned);
    Handle GetStructListElement(unsigned);
    unsigned GetListCount();
    unsigned *ReadDword(unsigned *);
    const wchar_t *GetWideStringPointer(unsigned, const wchar_t *const &);
    void RemoveListElement(unsigned);
    void ResizeList(unsigned);
    void NewStructBlock(unsigned);
    Handle ResolveStruct();
    void SetWideString(int, const wchar_t *const &);

    __forceinline void ResolveGeneric(Handle &result);
};

struct Handle : BlockRef
{
    unsigned offset;
    __forceinline Handle &operator=(const Handle &source)
    {
        Block *sourceBlock = source.block;
        unsigned sourceOffset = source.blockOffset;
        unsigned sourceType = source.offset;
        block = sourceBlock;
        blockOffset = sourceOffset;
        offset = sourceType;
        return *this;
    }
};

__forceinline void BlockRef::ResolveGeneric(Handle &result)
{
    Block *child = 0;
    unsigned flags, value;
    if (block->FindChild(blockOffset + 4, &child) && (static_cast<unsigned char>(*ReadDword(&flags) >> 30) & 1))
    {
        unsigned fieldType = (*ReadDword(&value) &= 0xbfffffff);
        result.block = child;
        result.offset = fieldType;
    }
    else
    {
        result.block = 0;
        result.offset = 0;
    }
}
} // namespace Gff4

class SaveGame
{
  public:
    static unsigned s_areaTemplate;
    Gff4::Handle GetRootStruct();
    Gff4::Handle GetAreaStruct(const ECBase::ECString &, bool);
    void GetAreaStruct(Gff4::BlockRef *, ECBase::ECString *, char);
};
class CCModule
{
  public:
    ECBase::ECString ForScript_GetName();
};
class CClientExoApp
{
  public:
    char pad0[0x14c];
    SaveGame *saveGame;
    int GetControlledCreatureId();
    CCArea *GetAreaById(unsigned);
    CCModule *GetModule();
    ECBase::ECString BuildModuleFolder(const ECBase::ECString &, int);
};
extern CClientExoApp *g_clientExoApp;
class CVirtualMachine
{
  public:
    void RunScript(const ECBase::ECString &, int, int, int);
};
extern CVirtualMachine *g_pVirtualMachine;
extern ECBase::ECString g_emptyString;
namespace ECBase
{
template <class T> T ECDynArray<T>::s_default;
template <class T> class ECList;
} // namespace ECBase
namespace Gff4
{
class StructReader
{
  public:
    int f[4];
};
} // namespace Gff4
class C2DASource
{
  public:
    virtual ~C2DASource()
    {
    }
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual int vf14() = 0;
    virtual int FindColumn(unsigned int columnHash) = 0;
    virtual int FindRow(int rowId) = 0;
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void *out) = 0;
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float *out) = 0;
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int *out) = 0;
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char *out) = 0;
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void *out) = 0;
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float *out) = 0;
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int *out) = 0;
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char *out) = 0;
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out) = 0;
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out) = 0;
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int *out) = 0;
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char *out) = 0;
    virtual bool GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash, void *out) = 0;
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int *out) = 0;
    bool FindRowAndColumn(unsigned int rowId, unsigned int columnHash, int *rowIndex, int *columnIndex);
};

class G2DA;
class M2DA : public C2DASource
{
  public:
    virtual ~M2DA();         // slot 0, 0x004ECC70
    virtual bool IsLoaded(); /* override slot 1, not yet matched, named after G2DA::IsLoaded */
    virtual bool Load();     /* override slot 2, not yet matched, named after G2DA::Load */
    virtual bool Reset();    // override slot 3, matched, 0x004EC900
    virtual unsigned int GetColumnCount();
    virtual int vf14();
    virtual int FindColumn(unsigned int columnHash); // override slot 6, matched, 0x004EC0E0
    virtual int FindRow(int rowId);                  // override slot 7, matched, 0x004EC130
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash,
                                  void *outWString); // override slot 8, matched, 0x004EBD80
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash,
                                 float *out); // override slot 9, matched, 0x004EBDD0
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash,
                               int *out); // override slot 10, matched, 0x004EBE20
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash,
                                unsigned char *out); // override slot 11, matched, 0x004EBE70
    virtual bool GetStringByIndices(int rowIndex, int columnIndex,
                                    void *outWString); // override slot 12, matched, 0x004EC250
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex,
                                   float *out); // override slot 13, matched, 0x004EC370
    virtual bool GetIntByIndices(int rowIndex, int columnIndex,
                                 int *out); // override slot 14, matched, 0x004EC420
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex,
                                  unsigned char *out); // override slot 15, matched, 0x004EC4D0
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash,
                                     void *out); // override slot 16, matched, 0x004EBB70
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash,
                                    void *out); // override slot 17, matched, 0x004EBBB0
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash,
                                  int *out); // override slot 18, matched, 0x004ECD50
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash,
                                   unsigned char *out); // override slot 19, matched, 0x004ECD90
    virtual bool GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash,
                                    void *out); // override slot 20, matched, 0x004EBC50
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex,
                                      int *out); // override slot 21, matched, 0x004EC580
    void ClearCounts();
    M2DA(void *name);
    M2DA(const ECBase::ECString &nameWString);
    void Clear();
    int InsertRowForId(int rowId);
    bool MergePart(G2DA *g2da);
    bool AddPart(void *g2da, bool reserveRows);
    bool AddPartFromResource(void *resource, bool reserveRows);
    bool AddOwnedPart(G2DA *part, bool reserveRows);
    bool AddPartFromResource(ECBase::ECString *resource, bool reserveRows);
    int AddMatchingParts(ECBase::ECList<ECBase::ECString> *resourceList, bool reserveRows);
    ECBase::ECString unk4;                 // +0x4 own, 6 files; also: ECBase::ECString unk4 (own,
                                           // 2 files), ? unk4 (own, 1 files)
    std::vector<Gff4::StructReader> unk20; // +0x20 own, 8 files; also: std::vector<void*> unk20 (own, 1
                                           // files), ? unk20 (own, 2 files); overlapped by weaker: int unk40
                                           // +0x2C
    std::vector<G2DA *> unk30;             // +0x30 own, 7 files; also: std::vector<C2DASource*> unk30 (own, 2
                                           // files), ECBase::ECDynArray<ECBase::unk_ptr> unk30 (own, 1
                                           // files), std::vector<G2DA*> unk30 (own, 1 files); overlapped by
                                           // weaker: unsigned char unk48 +0x34
    int unk40;                             // +0x40 own, 10 files
    int unk44;                             // +0x44 own, 10 files; also: int unk40 (own, 1 files)
    unsigned char unk48;                   // +0x48 own, 10 files; also: int unk44 (own, 1 files)
};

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
namespace Core
{
template <class T> class ListQueue
{
  public:
    int unk0, unk4, count;
    T PopFront();
};
} // namespace Core
namespace ECResMan
{
class NameList : public Core::ListQueue<ECBase::ECString>
{
  public:
    StackString defaultValue;
    NameList(ECBase::ECString);
    ~NameList();
    ECBase::ECList<ECBase::ECString> &List()
    {
        return *(ECBase::ECList<ECBase::ECString> *)this;
    }
};
class ResMan
{
  public:
    bool ListNames(void *, ECBase::ECString *, void *, void *, ECBase::ECString *);
};
ResMan *Manager();
} // namespace ECResMan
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
        g_pVirtualMachine->RunScript(*s, controlled, 1, 0x50);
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
        CCArea *area = (CCArea *)g_clientExoApp->GetAreaById(e->id);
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
        CCArea *area = (CCArea *)g_clientExoApp->GetAreaById(e->id);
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
            ECBase::ECString *source = &found->name;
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
    Gff4::Handle block;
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
    save->GetAreaStruct(&block, &name, 0);
    if (block.block != 0)
    {
        id = block.GetRawDword(0x17, &defaultId);
    }
    CCArea *area = (CCArea *)g_clientExoApp->GetAreaById(id);
    if (area != 0)
    {
        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, L"CSAreaList::LoadAreas() Trying to load an already loaded area! %i", id);
        return 0x12;
    }
    area = new CCArea(((Entry *)entries.At(buildCursor))->ref, 0, id);
    if (!area)
        return 0x12;
    if (!area->Load())
    {
        delete area;
        return 0x12;
    }
    int v = area->attr.Get();
    *(int *)reinterpret_cast<ECBase::ECDynArray<Entry> &>(entries).At(buildCursor) = v;
    ++buildCursor;
    return 0;
}

// From src/World/0x006FB3A0_CSAreaList_PrepareSaveStructs.cpp
#pragma inline_depth(255)
// FUNCTION: 0x006FB3A0
void CSAreaList::PrepareSaveStructs()
{
    using ECBase::ECString;
    using Gff4::BlockRef;
    using Gff4::Handle;
    buildCursor = 0;
    SaveGame *saveGame = g_clientExoApp->saveGame;
    Handle root = saveGame->GetRootStruct();
    Handle genericList = root.GetGenericListField(0x3e81);
    Handle structList = root.GetStructListField(0x3e81);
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
                Handle record;
                record.blockOffset = 0;
                do
                {
                    BlockRef element = genericList.GetGenericListElement(j);
                    element.ResolveGeneric(record);
                    if (record.block && name == record.GetWideStringPointer(1, 0))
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
                Handle record = structList.GetStructListElement(j);
                if (record.block && name == record.GetWideStringPointer(1, 0))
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
            Handle record;
            record.block = 0;
            record.blockOffset = 0;
            record.offset = 0;
            if (genericList.block)
            {
                BlockRef element = genericList.GetGenericListElement(start + i);
                element.NewStructBlock(SaveGame::s_areaTemplate);
                record = element.ResolveStruct();
            }
            else if (structList.block)
            {
                record = structList.GetStructListElement(start + i);
            }
            ECString name(area->GetResRef().ToCString());
            record.SetWideString(1, name.c_str());
        }
    }
}

// From src/World/0x006FBA00_CSAreaList_CollectPRCScripts.cpp
// FUNCTION: 0x006FBA00
int CSAreaList::CollectPRCScripts()
{
    ECResMan::NameList names((ECBase::ECString()));
    M2DA parts((void *)L"PRCSCR_");
    {
        ECBase::ECString gda(L"GDA");
        ECBase::ECString empty(L"");
        ECResMan::Manager()->ListNames(&names, &empty, &gda, 0, &g_emptyString);
    }

    int added = parts.AddMatchingParts(&names.List(), false);
    if (added == 0)
        goto finished;
    {
        int count = parts.unk44;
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
#pragma inline_depth(0)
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
        if (!names.count)
            return 0;

        entry.id = -1;
        StackString name;
        while (names.count)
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

// Restore inlining for STL template code emitted after ReadAreas.
#pragma inline_depth(255)
