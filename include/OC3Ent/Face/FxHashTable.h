#pragma once
#include <string.h>
#include "OC3Ent/Face/FxFaceGraphHashEntries.h"

namespace OC3Ent
{
namespace Face
{

// Graph names index either a node pointer or a compiled node number.
// The two 0x6010-byte tables have identical layouts and folded routines.
template <class Entry, class Value, class Bucket = FxArray<Entry> > struct FxHashTable
{
    unsigned count;       // +0x00
    unsigned removed;     // +0x04
    unsigned collisions;  // +0x08
    unsigned hits;        // +0x0C
    Bucket buckets[2048]; // +0x10

    FxHashTable() : count(0), removed(0), collisions(0), hits(0)
    {
    }

    ~FxHashTable()
    {
        Clear();
    }

    void Clear();                                      // 0x00A1B690
    bool Insert(const char *text, const Value &value); // 0x00A16010
    unsigned int CountNonEmpty() const;                // 0x00A19B20
    bool Contains(const char *text);                   // 0x00A1A9C0
    FxArchive &Serialize(FxArchive &archive);          // 0x00A1AF90
    bool Find(const char *text, Value &out);           // 0x00A1A920

  private:
    static const FxString &Key(const FxCompiledHashEntry &entry)
    {
        return entry.key;
    }

    static const FxString &Key(const FxFaceGraphNodeHashEntry &entry)
    {
        return entry.name;
    }

    static unsigned int GetValue(const FxCompiledHashEntry &entry)
    {
        return entry.value;
    }

    static FxFaceGraphNode *GetValue(const FxFaceGraphNodeHashEntry &entry)
    {
        return entry.node;
    }
};

typedef FxHashTable<FxFaceGraphNodeHashEntry, FxFaceGraphNode *> FxFaceGraphNodeHash;
typedef FxHashTable<FxCompiledHashEntry, unsigned int, FxCompiledHashBucket> FxCompiledFaceGraphHash;

static inline void HashNodeName(unsigned &hash, const char *text, unsigned length)
{
    for (unsigned i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
}

template <class Entry, class Value, class Bucket>
bool FxHashTable<Entry, Value, Bucket>::Find(const char *text, Value &out)
{
    unsigned hash = 0x1505;
    HashNodeName(hash, text, strlen(text));
    Bucket &bucket = buckets[hash & 0x7ff];
    Entry *entry = bucket.data;
    Entry *end = entry + bucket.count;
    for (; entry != end; ++entry)
    {
        if (Key(*entry) == text)
        {
            ++hits;
            out = GetValue(*entry);
            return true;
        }
    }
    return false;
}

template <class Entry, class Value, class Bucket>
bool FxHashTable<Entry, Value, Bucket>::Insert(const char *text, const Value &value)
{
    unsigned hash = 0x1505;
    HashNodeName(hash, text, strlen(text));
    Bucket &bucket = buckets[hash & 0x7ff];
    Entry *entry = bucket.data;
    Entry *end = entry + bucket.count;
    for (;; ++entry)
    {
        if (entry == end)
        {
            if (bucket.count)
                ++collisions;
            ++count;
            FxString name(text, ~0u);
            Entry inserted(name, value);
            bucket.PushBack(inserted);
            return true;
        }
        if (Key(*entry) == text)
        {
            ++hits;
            return false;
        }
    }
}

template <class Entry, class Value, class Bucket> void FxHashTable<Entry, Value, Bucket>::Clear()
{
    for (unsigned int i = 0; i < 2048; ++i)
    {
        Bucket &bucket = buckets[i];
        FxArrayStorage<Entry> old;
        old.data = 0;
        old.capacity = 0;
        old.count = 0;
        FxSwap(bucket.data, old.data);
        FxSwap(bucket.capacity, old.capacity);
        FxSwap(bucket.count, old.count);
        Entry *end = old.data + old.count;
        for (Entry *entry = old.data; entry != end; ++entry)
        {
            if (entry)
                entry->~Entry();
        }
        FxFree(old.data, old.capacity * sizeof(Entry));
    }
    count = 0;
    removed = 0;
    collisions = 0;
    hits = 0;
}

} // namespace Face
} // namespace OC3Ent
