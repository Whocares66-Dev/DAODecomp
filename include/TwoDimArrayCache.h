#pragma once
// A cache of 2DA rows built into entries on demand. vftable 0x00B1BB80: slot 0
// makes an entry, slot 1 is the scalar deleting destructor 0x00749DA0. Layout
// from structs.csv: entryLimit +4, entryList +8 (a Core::ListQueue, 0x10),
// entryMap +0x18: an ECBase::ECHashMap (its find 0x004DF9D0 tests the
// hash_map's list size at +0xC and walks lower_bound 0x00891200;
// ~TwoDimArrayCache 0x00749D10 frees the bucket vector at +0x2C and tidies the
// list at +0x1C).
#include "Core/ListQueue.h"
#include "ECBase/ECHashMap.h"

class TwoDimArrayCache
{
  public:
    class Entry
    {
      public:
        Entry()
        {
            Reset();
        }
        virtual ~Entry()
        {
        }
        virtual void Load() = 0;
        int key;                     // +0x04
        unsigned int referenceCount; // +0x08

        void Reset();
        __forceinline unsigned int GetReferenceCount() const
        {
            return referenceCount;
        }
    };

    // inline: g_projectileCache's dynamic initializer 0x00AD3370 builds entryList
    // (ListQueue(0) 0x004C5C60) and entryMap (the hash 0x00749F20, then its two
    // defaults at +0x40/+0x44 zeroed) itself; entryLimit is left alone
    TwoDimArrayCache() : entryList(0)
    {
    }
    // The three global caches pass their entry limit (20, 20, 50): the exe keeps the
    // base vftable and the limit as static data of g_appearanceCache and its siblings.
    __forceinline explicit TwoDimArrayCache(unsigned int limit) : entryLimit(limit), entryList(0)
    {
    }
    virtual Entry *CreateEntry() = 0;         // slot 0
    virtual ~TwoDimArrayCache();              // slot 1: 0x00749D10
    Entry *GetEntry(int key);                 // 0x004E1140
    Entry *AddReference(int key);             // 0x004E11F0
    void ReleaseReference(int key);           // 0x004E1210
    unsigned int entryLimit;                  // +0x04 0x004E116C
    Core::ListQueue<Entry *> entryList;       // +0x08 0x004E1162
    ECBase::ECHashMap<int, Entry *> entryMap; // +0x18 0x004E114B
};
