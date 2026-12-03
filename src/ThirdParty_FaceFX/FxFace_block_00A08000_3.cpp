#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include <string.h>

bool FUN_00A08DE0(OC3Ent::Face::FxString &value, const char *text);

namespace OC3Ent
{
namespace Face
{

template <> __declspec(noalias) void FxArray<FxUnknown_00A09060::Entry>::PushBack(const FxUnknown_00A09060::Entry &);

// Inserts a string and value into a hash bucket when the string is absent.
// From src/ThirdParty_FaceFX/0x00A09250_FUN_00A09250.cpp
// FUNCTION: 0x00A09250
bool FxUnknown_00A09060::Insert(const char *text, FxRefString **const &slot)
{
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    FxArray<Entry> *b = &buckets[hash & 0xfff];
    Entry *p = b->data;
    Entry *end = p + b->count;
    for (;;)
    {
        if (p == end)
            break;
        if (::FUN_00A08DE0(p->text, text))
        {
            ++hits;
            return false;
        }
        ++p;
    }
    if (b->count)
        ++collisions;
    ++count;
    FxString str(text, 0xffffffff);
    Entry entry(str, slot);
    b->PushBack(entry);
    return true;
}

} // namespace Face
} // namespace OC3Ent
