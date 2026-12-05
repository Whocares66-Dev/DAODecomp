#pragma once
#include "ECBase/ECDynArray.h"

class KeyedEntryList
{
  public:
    struct Entry;

    KeyedEntryList();
    void GetFirstAndLast(void *outFirst, void *outLast);
    void RemoveValue(void *value);
    static bool ReleaseIfListed(void *object);
    static void *TakeByKey(unsigned key, unsigned *extra);
    static void Replace(unsigned key, void *object, unsigned extra);
    static KeyedEntryList s_entries;

    ECBase::ECDynArray<Entry> entries; // VC8: first at +4, last at +8, capacity end at +12.
};

#include "Animation/KeyedEntryList/Entry.h"

inline KeyedEntryList::KeyedEntryList() : entries(0)
{
}
