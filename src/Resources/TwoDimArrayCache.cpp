#include "ECBase/ECHashParams.h"

// This unit's table orders its unsigned keys as signed values (jl, not jb, in
// the exe's insert 0x004E0050); the specialisation stays here so no other unit
// gains a declaration.
namespace ECBase
{
template <> class ECHashParams<unsigned int>
{
  public:
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(const unsigned int &key) const
    {
        return key;
    }
    bool operator()(const unsigned int &left, const unsigned int &right) const
    {
        return (int)left < (int)right;
    }
};
} // namespace ECBase
#include "TwoDimArrayCache.h"
#include "dao_vc8_intrin.h"

typedef TwoDimArrayCache::Entry *EntryPtr;
typedef stdext::_Hash<stdext::_Hmap_traits<unsigned int, EntryPtr, ECBase::ECHashParams<unsigned int>,
                                           std::allocator<std::pair<const unsigned int, EntryPtr> >, false> >
    EntryHash;

// The exe calls these list and hash members out of line.
namespace std
{
template __declspec(noinline) list<EntryPtr>::size_type list<EntryPtr>::size() const; // 0x007B51E0 (folded: Stub::GetDword_0x8)
template __declspec(noinline) EntryPtr &list<EntryPtr>::front();                      // 0x00697BF0
template __declspec(noinline) void list<EntryPtr>::push_back(const EntryPtr &value);  // 0x00698C30
} // namespace std
namespace stdext
{
// FUNCTION: 0x004E0050 stdext::_Hash<ECHashParams,unsigned int>::insert
template __declspec(noinline) std::pair<EntryHash::iterator, bool> EntryHash::insert(const EntryHash::value_type &value);
// FUNCTION: 0x004E07B0 stdext::_Hash<ECHashParams,unsigned int>::erase
template __declspec(noinline) EntryHash::size_type EntryHash::erase(const unsigned int &key);
} // namespace stdext

void TwoDimArrayCache::Entry::Reset()
{
    key = 0;
    referenceCount = 0;
}

// From src/Resources/0x004E1140_TwoDimArrayCache_GetEntry.cpp
// FUNCTION: 0x004E1140
TwoDimArrayCache::Entry *TwoDimArrayCache::GetEntry(unsigned int key)
{
    Entry *e = *entryMap.Find(key);
    if (e != 0)
    {
        return e;
    }
    {
        Entry *listed;
        if (entryList.size() >= entryLimit && entryList.front()->GetReferenceCount() <= 0)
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
TwoDimArrayCache::Entry *TwoDimArrayCache::AddReference(unsigned int key)
{
    Entry *entry = GetEntry(key);
    entry->referenceCount++;
    return entry;
}

// From src/Resources/0x004E1210_TwoDimArrayCache_ReleaseReference.cpp
// FUNCTION: 0x004E1210
void TwoDimArrayCache::ReleaseReference(unsigned int key)
{
    Entry *e = *entryMap.Find(key);
    if (e != 0 && e->referenceCount > 0 && --e->referenceCount == 0)
    {
        if (entryList.size() > entryLimit)
        {
            entryList.ListRemoveValue(&e);
            entryMap.erase(e->key);
            e->Destroy(1);
        }
    }
}

// From src/Resources/0x00749590_TwoDimArrayCache_DeleteEntries.cpp
// FUNCTION: 0x00749590
void TwoDimArrayCache::DeleteEntries()
{
    std::list<EntryPtr> *list = reinterpret_cast<std::list<EntryPtr> *>(this);
    for (std::list<EntryPtr>::iterator i = list->begin(); i != list->end(); ++i)
    {
        EntryPtr e = *i;
        if (e)
            e->Destroy(1);
    }
    list->clear();
}

// From src/Resources/0x00749D10_TwoDimArrayCache_TwoDimArrayCache.cpp
// FUNCTION: 0x00749D10
TwoDimArrayCache::~TwoDimArrayCache()
{
    reinterpret_cast<TwoDimArrayCache *>(&entryList)->DeleteEntries();
}
