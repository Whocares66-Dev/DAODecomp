#pragma once
#include "ECBase/ECDynArray.h"
namespace Graphics
{
class IBaseObject;
}

class KeyedEntryList
{
  public:
    // std::find at 0x00706470 compares all three fields and advances by 12 bytes.
    struct Entry
    {
        unsigned key;
        Graphics::IBaseObject *obj;
        unsigned value;

        bool operator==(const Entry &other) const
        {
            return key == other.key && obj == other.obj && value == other.value;
        }
    };

    KeyedEntryList();
    void GetFirstAndLast(Entry **outFirst, Entry **outLast);
    void RemoveValue(Entry *value);
    static bool ReleaseIfListed(Graphics::IBaseObject *object);
    static Graphics::IBaseObject *TakeByKey(unsigned key, unsigned *extra);
    static void Replace(unsigned key, Graphics::IBaseObject *object, unsigned extra);
    static KeyedEntryList s_entries;

    ECBase::ECDynArray<Entry> entries; // VC8: first at +4, last at +8, capacity end at +12.
};

inline KeyedEntryList::KeyedEntryList() : entries(0)
{
}
