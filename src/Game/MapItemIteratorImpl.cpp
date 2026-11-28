#include "MapItemIteratorImpl.h"

namespace SmartData
{
class Attribute
{
  public:
    int Get();
};
} // namespace SmartData

namespace
{
struct ItemMapWithDefaults : MapItemIteratorImpl::ItemMap
{
    unsigned int defaultKey;
    CCItem *defaultValue;

    __forceinline void Next(MapItemIteratorImpl::Cursor &cursor)
    {
        if (cursor.second)
        {
            ++cursor.first;
            if (cursor.first == end())
                cursor.second = false;
        }
    }
    __forceinline void Previous(MapItemIteratorImpl::Cursor &cursor)
    {
        if (cursor.second)
        {
            if (cursor.first == begin())
                cursor.second = false;
            else
                --cursor.first;
        }
    }
    __forceinline CCItem *&GetValue(MapItemIteratorImpl::Cursor &cursor)
    {
        return cursor.second ? cursor.first->second : defaultValue;
    }
    __forceinline const unsigned int &GetKey(MapItemIteratorImpl::Cursor &cursor)
    {
        return cursor.second ? cursor.first->first : defaultKey;
    }
};
} // namespace

template <> void MapItemIteratorImpl::ItemMap::_Mybase::const_iterator::_Inc();
template <> void MapItemIteratorImpl::ItemMap::_Mybase::const_iterator::_Dec();

// From src/Game/0x007642F0_MapItemIteratorImpl_MapItemIteratorImpl.cpp
// FUNCTION: 0x007642F0
MapItemIteratorImpl::MapItemIteratorImpl(void *pmap) : map((ItemMap *)pmap)
{
    ItemMap *m = *(ItemMap *volatile *)&map;
    if (m->empty())
    {
        *(volatile bool *)&cursor.second = false;
        return;
    }
    cursor.first = m->begin();
    *(volatile bool *)&cursor.second = true;
}

// From src/Game/0x00764330_MapItemIteratorImpl_Next.cpp
// FUNCTION: 0x00764330
void MapItemIteratorImpl::Next()
{
    ((ItemMapWithDefaults *)map)->Next(cursor);
}

// From src/Game/0x00764370_MapItemIteratorImpl_Previous.cpp
// FUNCTION: 0x00764370
void MapItemIteratorImpl::Previous()
{
    ((ItemMapWithDefaults *)map)->Previous(cursor);
}

// From src/Game/0x007643B0_MapItemIteratorImpl_Current.cpp
// FUNCTION: 0x007643B0
CCItem *MapItemIteratorImpl::Current()
{
    return ((ItemMapWithDefaults *)map)->GetValue(cursor);
}

// From src/Game/0x007643F0_MapItemIteratorImpl_CurrentId.cpp
// FUNCTION: 0x007643F0
int MapItemIteratorImpl::CurrentId()
{
    CCItem *&item = ((ItemMapWithDefaults *)map)->GetValue(cursor);
    return ((SmartData::Attribute *)((char *)item + 4))->Get();
}

// From src/Game/0x00764440_MapItemIteratorImpl_Key.cpp
// FUNCTION: 0x00764440
int MapItemIteratorImpl::Key()
{
    return ((ItemMapWithDefaults *)map)->GetKey(cursor);
}

MapItemIteratorImpl::~MapItemIteratorImpl()
{
}
