#include <new>
#include <string.h>
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"

namespace OC3Ent
{
namespace Face
{

template <> __declspec(noalias) void FxArray<FxUnknown_00A09060::Entry>::PushBack(const FxUnknown_00A09060::Entry &);

// FUNCTION: 0x00A09060
bool FxUnknown_00A09060::Find(const char *text, FxRefString **&out)
{
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    FxArray<Entry> *bucket = &buckets[hash & 0xfff];
    Entry *p = bucket->data;
    Entry *end = p + bucket->count;
    while (p != end)
    {
        if (p->text == text)
        {
            ++hits;
            out = p->slot;
            return true;
        }
        ++p;
    }
    return false;
}

// FUNCTION: 0x00A09100
void ConstructInternedNameEntry(FxUnknown_00A09060::Entry *storage, const FxUnknown_00A09060::Entry *source)
{
    new (storage) FxUnknown_00A09060::Entry(*source);
}

static __forceinline void AssignInternedName(FxUnknown_00A09060::Entry *destination,
                                             const FxUnknown_00A09060::Entry *source)
{
    if (destination != source)
    {
        unsigned int capacity;
        char *data;
        if (!source->text.buf.length)
        {
            capacity = 0;
            data = 0;
        }
        else
        {
            capacity = source->text.buf.length + 1;
            data = capacity == 0 ? 0 : static_cast<char *>(FxAlloc(capacity));
        }
        memcpy(data, source->text.buf.data, source->text.buf.length);
        unsigned int length = source->text.buf.length;
        if (length)
            data[length] = 0;
        char *oldData = destination->text.buf.data;
        static_cast<char *volatile &>(destination->text.buf.data) = data;
        unsigned int oldCapacity = static_cast<volatile unsigned &>(destination->text.buf.size);
        destination->text.buf.size = capacity;
        static_cast<volatile unsigned &>(destination->text.buf.length) = length;
        FxFree(oldData, oldCapacity);
        destination->slot = source->slot;
    }
}

// FUNCTION: 0x00A09160
template <> void FxArray<FxUnknown_00A09060::Entry>::Remove(unsigned int index)
{
    FxUnknown_00A09060::Entry *current = data + index;
    if (current != data + count - 1)
    {
        const FxUnknown_00A09060::Entry *next = current;
        do
        {
            AssignInternedName(current, next + 1);
            ++current;
            ++next;
        } while (current != data + count - 1);
    }
    --count;
    FxUnknown_00A09060::Entry *last = data + count;
    if (last)
        last->~Entry();
    last = data + count;
    memset((void *)last, 0, sizeof(*last));
}

// Inserts a string and value into a hash bucket when the string is absent.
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
        if (p->text == text)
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

// FUNCTION: 0x00A09390
bool FxUnknown_00A09060::Remove(const char *text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    FxArray<Entry> *bucket = &buckets[hash & 0xfff];
    Entry *item = bucket->data;
    Entry *end = item + bucket->count;
    while (item != end)
    {
        if (item->text == text)
        {
            ++removed;
            bucket->Remove(item - bucket->data);
            return true;
        }
        ++item;
    }
    return false;
}

// FUNCTION: 0x00A09850
void FxUnknown_00A09060::Clear()
{
    for (unsigned int i = 0; i < 4096; ++i)
    {
        FxArray<Entry> &bucket = buckets[i];
        Entry *data = (Entry *volatile &)bucket.data;
        (Entry *volatile &)bucket.data = 0;
        unsigned int capacity = (volatile unsigned int &)bucket.capacity;
        (volatile unsigned int &)bucket.capacity = 0;
        unsigned int count = (volatile unsigned int &)bucket.count;
        (volatile unsigned int &)bucket.count = 0;
        Entry *end = data + count;
        for (Entry *item = data; item != end; ++item)
            if (item)
                item->~Entry();
        FxFree(data, capacity * sizeof(Entry));
    }
    count = 0;
    removed = 0;
    collisions = 0;
    hits = 0;
}

// FUNCTION: 0x00A09D00
FxUnknown_00A09060::~FxUnknown_00A09060()
{
    Clear();
}

} // namespace Face
} // namespace OC3Ent
