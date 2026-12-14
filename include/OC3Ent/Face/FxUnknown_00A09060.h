#pragma once
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{

class FxRefString;

// Provisional class name. The intern table hashes into 4096 buckets at +0x10.
// Each 16-byte entry holds a counted string followed by a pointer to a slot in
// the name list.
class FxUnknown_00A09060
{
  public:
    struct Entry
    {
        Entry(const FxString &s, FxRefString **const &entrySlot) : text(s, FxString::CopyBuffer()), slot(entrySlot)
        {
        }

        Entry(const Entry &other) : text(other.text, FxString::CopyBuffer()), slot(other.slot)
        {
        }

        explicit __forceinline Entry(const Entry *other) : text(other->text), slot(other->slot)
        {
        }

        FxString text;
        FxRefString **slot;
    };

    bool Find(const char *text, FxRefString **&slot);         // 0x00A09060
    bool Insert(const char *text, FxRefString **const &slot); // 0x00A09250
    bool Remove(const char *text);                            // 0x00A09390
    void Clear();                                             // 0x00A09850
    ~FxUnknown_00A09060();                                    // 0x00A09D00

    unsigned int count;
    unsigned int removed;
    unsigned int collisions;
    unsigned int hits;
    FxArray<Entry> buckets[4096];
};

// The destructor of each bucket is the array destruction callback at 0x00A09450.
template <> inline FxArray<FxUnknown_00A09060::Entry>::~FxArray()
{
    FxArray<FxUnknown_00A09060::Entry>::DestroyRange(data, data + count);
    ReleaseStorage();
}

} // namespace Face
} // namespace OC3Ent
