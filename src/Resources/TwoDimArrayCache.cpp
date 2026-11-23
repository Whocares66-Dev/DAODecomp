#define list real_list
#include <list>
#undef list
#include "../../include/TwoDimArrayCache.h"

void TwoDimArrayCache::Entry::Reset() { key = 0; referenceCount = 0; }

// From src/Resources/0x004E1140_TwoDimArrayCache_GetEntry.cpp
// FUNCTION: 0x004E1140
void* TwoDimArrayCache::GetEntry(volatile unsigned int key)
{
    std::map<unsigned int, Entry*>& m = entryMap;
    Entry** slot = m.find_or_default((const unsigned int*)&key);
    if (*slot != 0) {
        return *slot;
    }

    Entry* e;
    union { Entry* local; EntryKeyPair<Entry*> p; } temp;
    if (entryList.GetDword_0x8() >= entryLimit &&
        entryList.front()->GetReferenceCount() <= 0) {
        e = (Entry*)entryList.PopFront();
        temp.local = e;
        m.FUN_004E07B0((unsigned int)&e->key);
    } else {
        e = CreateEntry();
        temp.local = e;
    }
    e->Reset();
    unsigned int k = key;
    e->key = k;
    _ReadWriteBarrier();
    e->Load();
    {

        entryList.push_back(temp.local);
    }
    {
        temp.p.key = k;
        temp.p.entry = e;
        m.FUN_004E0050(&temp.p);
    }
    return e;
}

// From src/Resources/0x004E11F0_TwoDimArrayCache_AddReference.cpp
// FUNCTION: 0x004E11F0
void* TwoDimArrayCache::AddReference(unsigned int key)
{
    void* entry = GetEntry(key);
    *(int*)((char*)entry + 8) = *(int*)((char*)entry + 8) + 1;
    return entry;
}

// From src/Resources/0x004E1210_TwoDimArrayCache_ReleaseReference.cpp
// FUNCTION: 0x004E1210
void TwoDimArrayCache::ReleaseReference(unsigned int key)
{
    TwoDimArrayCache_Entry* e = *entryMap.find_or_default(&key);
    key = (unsigned int)e;
    if (e != 0 && e->refCount > 0 && --(*(volatile unsigned int*)&e->refCount) == 0) {
        if (entryList.GetDword_0x8() > entryLimit) {
            entryList.ListRemoveValue(&key);
            entryMap.FUN_004E07B0((unsigned int)&e->pad4);
            e->Destroy(1);
        }
    }
}

// From src/Resources/0x00749590_TwoDimArrayCache_DeleteEntries.cpp
// FUNCTION: 0x00749590
void TwoDimArrayCache::DeleteEntries() {
    for (std::real_list<TwoDimArrayCache_Entry*>::iterator i = ((std::real_list<TwoDimArrayCache_Entry*>*)this)->begin(); i != ((std::real_list<TwoDimArrayCache_Entry*>*)this)->end(); ++i) {
        TwoDimArrayCache_Entry* e = *i; if (e) e->Destroy(1);
    }
    ((std::real_list<TwoDimArrayCache_Entry*>*)this)->clear();
}

// From src/Resources/0x00749D10_TwoDimArrayCache_TwoDimArrayCache.cpp
// FUNCTION: 0x00749D10
TwoDimArrayCache::~TwoDimArrayCache() {
    ((TwoDimArrayCache*)((char*)this + 8))->DeleteEntries();
    if (field2C) operator delete(field2C);
    field2C = 0; field30 = 0; field34 = 0;
}


