#pragma once
#include <stddef.h>
#include <map>
#include <utility>
#include "ItemIteratorImpl.h"

class CCItem;

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    typedef std::map<unsigned int, CCItem*> ItemMap;
    typedef std::pair<ItemMap::iterator, bool> Cursor;

    MapItemIteratorImpl(void* map);     // 0x007642F0
    virtual ~MapItemIteratorImpl();     // 0x007F4E50
    virtual void Next();                // 0x00764330
    virtual void Previous();            // 0x00764370
    virtual int IsValid();              // 0x004FE920
    virtual CCItem* Current();          // 0x007643B0
    virtual int CurrentId();            // 0x007643F0
    int Key();                          // 0x00764440

    ItemMap* map;                       // +0x04
    Cursor cursor;                      // +0x08 (iterator +0x08, valid +0x10)
};
typedef char MapItemIteratorImpl_off_map[offsetof(MapItemIteratorImpl, map) == 0x04 ? 1 : -1];
typedef char MapItemIteratorImpl_off_cursor[offsetof(MapItemIteratorImpl, cursor) == 0x08 ? 1 : -1];
typedef char MapItemIteratorImpl_size[sizeof(MapItemIteratorImpl) == 0x14 ? 1 : -1];
