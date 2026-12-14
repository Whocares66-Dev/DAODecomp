// The original translation unit of the object 0x00764200..0x00764500 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "CCItem.h"
#include "ArrayItemIteratorImpl.h"
#include "ItemIteratorImpl.h"
#include "MapItemIteratorImpl.h"
#include "SmartData/Attribute.h"

// Map<K, V>::Next's counterpart: steps the cursor back, invalidating it at the first entry.
static inline void PreviousEntry(MapItemIteratorImpl::ItemMap &map, MapItemIteratorImpl::Cursor &cursor)
{
    if (cursor.valid)
    {
        if (cursor.it == map.entries.begin())
            cursor.valid = false;
        else
            --cursor.it;
    }
}

// FUNCTION: 0x00764200
void ArrayItemIteratorImpl::Next()
{
    ++index;
}

// FUNCTION: 0x00764210
void ArrayItemIteratorImpl::Previous()
{
    --index;
}

// FUNCTION: 0x00764220 ItemIteratorImpl::~ItemIteratorImpl

// FUNCTION: 0x00764250
CCItem *ArrayItemIteratorImpl::Current()
{
    return items[index];
}

// FUNCTION: 0x00764280
int ArrayItemIteratorImpl::CurrentId()
{
    return items[index]->CGameObject_data.Get();
}

// FUNCTION: 0x007642C0
bool ArrayItemIteratorImpl::IsValid()
{
    return index < items.size();
}

// FUNCTION: 0x007642F0
MapItemIteratorImpl::MapItemIteratorImpl(ItemMap *pmap) : map(pmap)
{
    ItemMap *m = map;
    if (m->entries.empty())
    {
        cursor.valid = false;
        return;
    }
    cursor.it = m->entries.begin();
    cursor.valid = true;
}

// FUNCTION: 0x00764330
void MapItemIteratorImpl::Next()
{
    map->Next(cursor);
}

// FUNCTION: 0x00764370
void MapItemIteratorImpl::Previous()
{
    PreviousEntry(*map, cursor);
}

// FUNCTION: 0x007643B0
CCItem *MapItemIteratorImpl::Current()
{
    return map->Value(cursor);
}

// FUNCTION: 0x007643F0
int MapItemIteratorImpl::CurrentId()
{
    CCItem *const &item = map->Value(cursor);
    return item->CGameObject_data.Get();
}

// FUNCTION: 0x00764440
int MapItemIteratorImpl::Key()
{
    return map->Key(cursor);
}

MapItemIteratorImpl::~MapItemIteratorImpl()
{
}

// FUNCTION: 0x00764480
ArrayItemIteratorImpl::~ArrayItemIteratorImpl()
{
}

// FUNCTION: 0x007644A0
ArrayItemIteratorImpl::ArrayItemIteratorImpl(ECBase::ECDynArray<CCItem *> *itemArray) : items(*itemArray)
{
    index = 0;
}

// folded in the exe with Stub::GetByte_0x10 (0x004FE920)
bool MapItemIteratorImpl::IsValid()
{
    return cursor.valid;
}
