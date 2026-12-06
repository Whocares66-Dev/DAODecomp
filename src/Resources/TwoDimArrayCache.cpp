// The original translation unit of the object 0x004E1140..0x004E2900 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ECBase/ECHashParams.h"
#include "TwoDimArrayCache.h"
#include "dao_vc8_intrin.h"

typedef TwoDimArrayCache::Entry *EntryPtr;

typedef stdext::_Hash<stdext::_Hmap_traits<int, EntryPtr, ECBase::ECHashParams<int>,
                                           std::allocator<std::pair<const int, EntryPtr> >, false> >
    EntryHash;

// The exe calls these list and hash members out of line.

namespace std
{
template __declspec(noinline) EntryPtr &list<EntryPtr>::front(); // 0x00697BF0

template __declspec(noinline) void list<EntryPtr>::push_back(const EntryPtr &value); // 0x00698C30

} // namespace std

#include "IniFile.h"
#include <new>
#include <windows.h>

void TwoDimArrayCache::Entry::Reset()
{
    key = 0;
    referenceCount = 0;
}

template <class T> static __forceinline typename std::list<T>::size_type CallListSize(const std::list<T> *v)
{
    __pragma(inline_depth(0)) typename std::list<T>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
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
    {
        Entry *listed;
        if (CallListSize(&entryList) >= entryLimit && entryList.front()->GetReferenceCount() <= 0)
        {
            listed = e = entryList.PopFront();
            entryMap.erase(e->key);
        }
        else
        {
            listed = e = CreateEntry();
        }
        e->Reset();
        e->key = key;
        _ReadWriteBarrier(); // carried from master's matched form: keeps the key
                             // store before the vtable load (open)
        e->Load();
        entryList.push_back(listed);
    }
    entryMap.insert(EntryHash::value_type(key, e));
    return e;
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
        if (CallListSize(&entryList) > entryLimit)
        {
            entryList.ListRemoveValue(&e);
            entryMap.erase(e->key);
            e->Destroy(1);
        }
    }
}

// The folded body behind several -1 returns; MaterialStateBuilderXML2::EndElement calls it for the cleared sampler id.
// FUNCTION: 0x004E13D0
int __cdecl FUN_004E13D0()
{
    return -1;
}

extern const wchar_t *g_iniUnassigned; // 0x00BF4890

// FUNCTION: 0x004E1BF0
bool IniFile::ReadIniString(ECBase::ECString &out, const ECBase::ECString &file, const ECBase::ECString &section,
                            const ECBase::ECString &key)
{
    wchar_t buffer[256];
    DWORD length = GetPrivateProfileStringW(section.c_str(), key.c_str(), L"", buffer, 0x200, file.c_str());
    if (length == 0xFF || length == 0xFE)
    {
        return false;
    }
    out.Assign(buffer);
    if (out == g_iniUnassigned)
    {
        out.Assign(L"");
    }
    return length > 0;
}

// FUNCTION: 0x004E1CD0
bool IniFile::WriteIniString(const ECBase::ECString &value, const ECBase::ECString &file,
                             const ECBase::ECString &section, const ECBase::ECString &key)
{
    const wchar_t *text = g_iniUnassigned;
    if (!value.empty())
    {
        text = value.c_str();
    }
    return WritePrivateProfileStringW(section.c_str(), key.c_str(), text, file.c_str()) != 0;
}
