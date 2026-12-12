// The original translation unit of the object 0x004DF4F0..0x004E1140 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include <windows.h>
#include "GdaStore.h"
#include "ECBase/ECString.h"
#include "ECResMan/NameList.h"
#include "ECResMan/ResMan.h"
#include "G2DA.h"
#include "M2DA.h"
#include "ECBase/ECHashParams.h"
#include "TwoDimArrayCache.h"
#include "ECBase/ECListFront.h"

extern ECBase::ECString g_emptyString;

typedef Map<unsigned int, C2DASource *> TableMap;

typedef Map<unsigned int, M2DA *>::Tree IndexedTableTree;

template __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair();

typedef TwoDimArrayCache::Entry *EntryPtr;

template __declspec(noinline) std::pair<std::list<EntryPtr>::iterator, bool>::pair();
template __declspec(noinline) void std::list<EntryPtr>::push_back(const EntryPtr &value);
template __declspec(noinline) std::list<EntryPtr>::size_type std::list<EntryPtr>::size() const;

// VC8 inlined one level of _Erase inside GdaStore::DeleteIndexedTables while keeping _Tree::erase(first, last)
// at 201B (calling _Erase out of line).
struct IndexedTableTreeAccess : IndexedTableTree
{
    __forceinline void ClearOneLevel()
    {
        _Nodeptr root = _Root();
        for (_Nodeptr next = root; !_Isnil(next); root = next)
        {
            _Nodeptr right = _Right(next);
            __pragma(inline_depth(0)) _Erase(right);
            __pragma(inline_depth(255)) next = _Left(next);
            this->_Alnod.destroy(root);
            this->_Alnod.deallocate(root, 1);
        }
        _Root() = _Myhead;
        _Mysize = 0;
        _Lmost() = _Myhead;
        _Rmost() = _Myhead;
    }
};

// FUNCTION: 0x004DF4F0
bool GdaStore::GetRowId(int row, int *value)
{
    if (indexTable == 0)
        return false;
    int column = indexTable->FindColumn(0x66FBC936);
    return indexTable->GetIntByIndices(row, column, value);
}

// FUNCTION: 0x004DF530
bool GdaStore::GetRowWorksheet(int row, ECBase::ECString *text)
{
    if (indexTable == 0)
        return false;
    int column = indexTable->FindColumn(0xABD5A48D);
    return indexTable->GetStringByIndices(row, column, text);
}

// FUNCTION: 0x004DF580
C2DASource *GdaStore::FindTable(unsigned int tableId)
{
    int row = indexTable->FindRow(tableId);
    if (row == -1)
        return 0;
    if (row < 0 || tableSlots[row] == 0)
    {
        ECBase::ECString name;
        ECBase::ECString worksheet;
        if (!GetRowWorksheet(row, &worksheet))
            return 0;
    }
    return tableSlots[row];
}

// FUNCTION: 0x004DF700 Map<unsigned int, C2DASource *>::Contains
// FUNCTION: 0x004DF870
int GdaStore::DeleteNamedTables()
{
    TableMap::Iterator position;
    environmentTables.Begin(position);
    while (position.valid)
    {
        C2DASource *table = environmentTables.Value(position);
        if (table != 0)
        {
            table->Reset();
            delete table;
        }
        environmentTables.Next(position);
    }
    environmentTables.entries.clear();
    return 1;
}

// FUNCTION: 0x004DF940
void GdaStore::DeleteIndexedTables()
{
    int i = 0;
    if (tableSlotCount > 0)
    {
        do
        {
            if (tableSlots[i] != 0)
            {
                C2DASource *table = tableSlots[i];
                if (table != 0)
                    delete table;
                tableSlots[i] = 0;
            }
            ++i;
        } while (i < tableSlotCount);
    }
    static_cast<IndexedTableTreeAccess &>(nameMap.entries).ClearOneLevel();
}

// FUNCTION: 0x004DFA60
ECResMan::NameList::NameList(ECBase::ECString fallback) : ListQueue<ECBase::ECString>(CopyFallback(), fallback)
{
}

// From src/Resources/0x004DFAE0_ECResMan_NameList_NameList.cpp
// FUNCTION: 0x004DFAE0
ECResMan::NameList::~NameList()
{
}

// FUNCTION: 0x004DFDB0 std::list<ECBase::ECString>::_Splice

// FUNCTION: 0x004DFE00 std::list<ECBase::ECString>::push_front

// FUNCTION: 0x004DFEC0
template <> inline __declspec(noinline) void std::list<ECBase::ECString>::merge(std::list<ECBase::ECString> &_Right)
{
    if (&_Right != this)
    {
        iterator _First1 = begin(), _Last1 = end();
        iterator _First2 = _Right.begin(), _Last2 = _Right.end();
        while (_First1 != _Last1 && _First2 != _Last2)
        {
            if (std::less<ECBase::ECString>()(*_First2, *_First1))
            {
                iterator _Mid2 = _First2;
                _Splice(_First1, _Right, _First2, ++_Mid2, 1);
                _First2 = _Mid2;
            }
            else
            {
                ++_First1;
            }
        }
        if (_First2 != _Last2)
        {
            _Splice(_Last1, _Right, _First2, _Last2, _Right._Mysize);
        }
    }
}

// FUNCTION: 0x004E0050 stdext::_Hash<ECHashParams,int>::insert
// FUNCTION: 0x004E04D0 stdext::_Hash<stdext::_Hmap_traits<int,TwoDimArrayCache::Entry*> >::erase(std::list<std::pair<int const, TwoDimArrayCache::Entry *>, std::allocator<std::pair<int const, TwoDimArrayCache::Entry *> > >::_Iterator<1>, std::list<std::pair<int const, TwoDimArrayCache::Entry *>, std::allocator<std::pair<int const, TwoDimArrayCache::Entry *> > >::_Iterator<1>)

// FUNCTION: 0x004E0590
C2DASource *GdaStore::FindTableByName(const ECBase::ECString &name)
{
    if (!name.empty())
    {
        unsigned int key = name.Trim(L" \t").ToLowerAscii().Crc32();
        if (nameMap.entries.find(key) != nameMap.entries.end())
            return nameMap.entries[key];
        if (environmentTables.Contains(key))
            return environmentTables.entries[key];
    }
    return 0;
}

// FUNCTION: 0x004E0690
void GdaStore::BuildTable(int slot, ECBase::ECString &worksheetName, ECResMan::NameList &fileList)
{
    M2DA *table = new M2DA(worksheetName);
    if (table->AddMatchingParts(&fileList, false) < 0)
    {
        if (table != 0)
        {
            delete table;
            return;
        }
    }
    else
    {
        unsigned int key = worksheetName.Trim(L" \t").ToLowerAscii().Crc32();
        tableSlots[slot] = table;
        nameMap.entries[key] = table;
    }
}

// FUNCTION: 0x004E07B0 stdext::_Hash<ECHashParams,int>::erase

// FUNCTION: 0x004E0820 std::list<ECBase::ECString>::sort

// FUNCTION: 0x004E0A90
GdaStore::GdaStore()
{
    tableSlotCount = 0;
    tableSlots = 0;
}

// FUNCTION: 0x004E0B30
GdaStore::~GdaStore()
{
    DeleteNamedTables();
    DeleteIndexedTables();
}

// FUNCTION: 0x004E0BF0
void GdaStore::Load()
{
    Sleep(100);
    DeleteIndexedTables();
    ECResMan::NameList names((ECBase::ECString()));
    ECResMan::Manager()->ListNames(&names, L"", L"GDA", 0, g_emptyString);
    if (names.size() != 0)
    {
        M2DA *table = new M2DA(L"M2DA_");
        indexTable = table;
        if (indexTable == 0)
            return;

        table->AddMatchingParts(&names, false);
        tableSlotCount = indexTable->GetRowCount();
        tableSlots = new C2DASource *[tableSlotCount];
        ECBase::ECString worksheet;
        ECResMan::NameList one((ECBase::ECString()));
        for (int i = 0; i < tableSlotCount; ++i)
        {
            tableSlots[i] = 0;
            int id;
            if (GetRowWorksheet(i, &worksheet) == true && worksheet.length() > 0 && GetRowId(i, &id) == true)
            {
                if ((unsigned int)(id - 0x2711) <= 0x3e6)
                {
                    one.Clear();
                    one.push_front(worksheet + L".gda");
                    BuildTable(i, worksheet, one);
                }
                else
                {
                    BuildTable(i, worksheet, names);
                }
            }
        }
    }
}

// FUNCTION: 0x004E0EA0
int GdaStore::LoadEnvironmentTables()
{
    Sleep(100);
    ECResMan::NameList names((ECBase::ECString()));
    ECResMan::Manager()->ListNames(&names, L"", L"GDA", 0, L"ENV:");
    names.sort();
    ECResMan::NameList::Cursor position;
    names.GetFirst(&position);
    while (position.second)
    {
        ECBase::ECString *name = position.second ? &*position.first : &names.defaultValue;
        unsigned int length = name->GetLength();
        if (length != 0)
        {
            ECBase::ECString stem = name->CheckedSubstring(0, length - 4);
            unsigned int key = stem.Trim(L" \t").ToLowerAscii().Crc32();
            G2DA *table = new G2DA(*name);
            if (table->Load())
            {
                environmentTables.entries[key] = table;
            }
            else
            {
                delete table;
            }
        }
        names.GetNext_0xC(&position);
    }
    return 1;
}

void TwoDimArrayCache::Entry::Reset()
{
    key = 0;
    referenceCount = 0;
}

// From src/Resources/0x004E1140_TwoDimArrayCache_GetEntry.cpp
// FUNCTION: 0x004E1140
TwoDimArrayCache::Entry *TwoDimArrayCache::GetEntry(int key)
{
    Entry *e = *entryMap.Find(key);
    if (e != 0)
    {
        return e;
    }
    Entry *entry;
    if (entryList.size() >= entryLimit && entryList.front()->GetReferenceCount() <= 0)
    {
        entry = entryList.PopFront();
        entryMap.erase(entry->key);
    }
    else
    {
        entry = CreateEntry();
    }
    entry->Reset();
    entry->key = key;
    entry->Load();
    entryList.push_back(entry);
    entryMap.insert(ECBase::ECHashMap<int, EntryPtr>::value_type(key, entry));
    return entry;
}

// From src/Resources/0x004E11F0_TwoDimArrayCache_AddReference.cpp
// FUNCTION: 0x004E11F0
TwoDimArrayCache::Entry *TwoDimArrayCache::AddReference(int key)
{
    Entry *entry = GetEntry(key);
    entry->referenceCount++;
    return entry;
}

// From src/Resources/0x004E1210_TwoDimArrayCache_ReleaseReference.cpp
// FUNCTION: 0x004E1210
void TwoDimArrayCache::ReleaseReference(int key)
{
    Entry *e = *entryMap.Find(key);
    if (e != 0 && e->referenceCount > 0 && --e->referenceCount == 0)
    {
        if (entryList.size() > entryLimit)
        {
            entryList.ListRemoveValue(&e);
            entryMap.erase(e->key);
            delete e;
        }
    }
}
