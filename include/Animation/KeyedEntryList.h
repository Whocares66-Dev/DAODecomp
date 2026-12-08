#pragma once
#include "ECBase/ECDynArray.h"
namespace Graphics { class IBaseObject; }

class KeyedEntryList
{
  public:
    struct Entry;

    KeyedEntryList();
    void GetFirstAndLast(Entry **outFirst, Entry **outLast);
    void RemoveValue(Entry *value);
    static bool ReleaseIfListed(Graphics::IBaseObject *object);
    static Graphics::IBaseObject *TakeByKey(unsigned key, unsigned *extra);
    static void Replace(unsigned key, Graphics::IBaseObject *object, unsigned extra);
    static KeyedEntryList s_entries;

    ECBase::ECDynArray<Entry> entries; // VC8: first at +4, last at +8, capacity end at +12.
};

#include "Animation/KeyedEntryList/Entry.h"

inline KeyedEntryList::KeyedEntryList() : entries(0)
{
}
