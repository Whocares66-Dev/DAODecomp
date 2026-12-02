// The original translation unit of the object 0x00764200..0x00764550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CCItem.h"
#include "ArrayItemIteratorImpl.h"
#include "ItemIteratorImpl.h"
#include "MapItemIteratorImpl.h"
#include "SmartData/Attribute.h"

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

template __declspec(noinline) void MapItemIteratorImpl::ItemMap::_Mybase::const_iterator::_Dec();

#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <dao_x87.h>
#include <xmmintrin.h>

template <> std::wostream &std::operator<<(std::wostream &, const wchar_t *);

template <> std::wostream &std::wostream::operator<<(float);

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

// FUNCTION: 0x00764200
void ArrayItemIteratorImpl::Next()
{
    unk14 += 1;
}

// FUNCTION: 0x00764210
void ArrayItemIteratorImpl::Previous()
{
    unk14 -= 1;
}

// Emit the inline destructor and its vftable for standalone verification.
// FUNCTION: 0x00764220 ItemIteratorImpl::~ItemIteratorImpl
void VerifyItemIteratorImplDestructor(ItemIteratorImpl *iterator)
{
    iterator->ItemIteratorImpl::~ItemIteratorImpl();
}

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
int ArrayItemIteratorImpl::IsValid()
{
    return index < items.size();
}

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
    return ((SmartData::Attribute<unsigned int> *)((char *)item + 4))->Get();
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

// FUNCTION: 0x00764480
ArrayItemIteratorImpl::~ArrayItemIteratorImpl()
{
}

// FUNCTION: 0x007644A0
ArrayItemIteratorImpl::ArrayItemIteratorImpl(void *itemArray)
    : items(*static_cast<ECBase::ECDynArray<CCItem *> *>(itemArray))
{
    index = 0;
}

// From src/Core/0x00764500_Vector3_NotEquals3.cpp
// FUNCTION: 0x00764500
bool Vector3::NotEquals3(void *other)
{
    Vector3 *o = (Vector3 *)other;
    int eq;
    if (x == o->x && y == o->y && z == o->z)
        eq = 1;
    else
        eq = 0;
    return !(unsigned char)eq;
}
