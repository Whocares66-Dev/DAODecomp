#include <new>
#include "OC3Ent/Face/FxUnknown_00A09060.h"

bool FUN_00A08DE0(OC3Ent::Face::FxString& value, const char* text);

namespace OC3Ent {
namespace Face {

// FUNCTION: 0x00A09060
bool FxUnknown_00A09060::Find(const char* text, FxRefString**& out) {
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i) hash = hash * 33 + text[i];
    FxArray<Entry>* bucket = &buckets[hash & 0xfff];
    Entry* p = bucket->data;
    Entry* end = p + bucket->count;
    while (p != end) {
        if (FUN_00A08DE0(p->text, text)) {
            ++hits;
            out = p->slot;
            return true;
        }
        ++p;
    }
    return false;
}

// FUNCTION: 0x00A09100
void ConstructInternedNameEntry(FxUnknown_00A09060::Entry* storage,
                               const FxUnknown_00A09060::Entry* source)
{
    new (storage) FxUnknown_00A09060::Entry(*source);
}

// FUNCTION: 0x00A09390
bool FxUnknown_00A09060::Remove(const char* text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    FxArray<Entry>* bucket = &buckets[hash & 0xfff];
    Entry* item = bucket->data;
    Entry* end = item + bucket->count;
    while (item != end) {
        if (FUN_00A08DE0(item->text, text)) {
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
    for (unsigned int i = 0; i < 4096; ++i) {
        FxArray<Entry>& bucket = buckets[i];
        Entry* data = (Entry* volatile&)bucket.data;
        (Entry* volatile&)bucket.data = 0;
        unsigned int capacity = (volatile unsigned int&)bucket.capacity;
        (volatile unsigned int&)bucket.capacity = 0;
        unsigned int count = (volatile unsigned int&)bucket.count;
        (volatile unsigned int&)bucket.count = 0;
        Entry* end = data + count;
        for (Entry* item = data; item != end; ++item)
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

}
}
