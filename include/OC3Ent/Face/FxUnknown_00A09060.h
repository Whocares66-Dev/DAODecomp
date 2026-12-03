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
        __forceinline Entry(const FxString &s, FxRefString **const &entrySlot)
            : text(s, FxString::CopyBuffer()), slot(entrySlot)
        {
        }

        __forceinline Entry(const Entry &other) : text(other.text, FxString::CopyBuffer()), slot(other.slot)
        {
        }

        explicit __forceinline Entry(const Entry *other) : text(other->text), slot(other->slot)
        {
        }

        FxString text;
        FxRefString **slot;
    };

    __declspec(noalias) bool Find(const char *text,
                                  FxRefString **&slot);       // 0x00A09060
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

// 0x00A09850 visits all 4096 12-byte buckets and frees entries at a 0x10
// stride.
typedef char FxNameHashEntry_size[sizeof(FxUnknown_00A09060::Entry) == 0x10 ? 1 : -1];
typedef char FxNameHash_size[sizeof(FxUnknown_00A09060) == 0xC010 ? 1 : -1];

} // namespace Face
} // namespace OC3Ent
