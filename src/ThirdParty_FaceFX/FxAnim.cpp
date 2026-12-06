#include <intrin.h>
#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxAnimGroup.h"
#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{

template <> void FxArray<FxAnim::NamedValue>::Clear();

FxClass *g_fxAnimClass;
FxClass *g_fxAnimGroupClass;
extern FxClass *g_fxNamedObjectClass;

void ConstructAtFxAnimCurve(FxAnimCurve *curve);

template <class T> static __forceinline void SerializeCurve(T *element, FxArchive &archive)
{
    element->Serialize(archive);
}

template <> inline FxArray<FxAnimCurve>::~FxArray();
template <> void FxArray<FxAnimCurve>::Clear();

FxArrayStorage<FxAnimCurve>::~FxArrayStorage()
{
    FxAnimCurve *end = data + count;
    for (FxAnimCurve *element = data; element != end; ++element)
        if (element)
            element->~FxAnimCurve();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> __forceinline FxArray<FxAnimCurve>::FxArray(unsigned int length) : FxArrayStorage<FxAnimCurve>(length)
{
}

template <> inline FxArray<FxAnimCurve>::~FxArray()
{
}

// FUNCTION: 0x00A0C740
void ConstructAtFxAnimCurve(FxAnimCurve *curve)
{
    new (curve) FxAnimCurve;
}

// FUNCTION: 0x00A0C790
void FxArchive::ByteSwap32Array(void *buffer, unsigned int count)
{
    typedef unsigned char WordBytes[4];
    WordBytes *words = static_cast<WordBytes *>(buffer);
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int left = 0;
        unsigned int right = 3;
        do
        {
            words[i][left] ^= words[i][right];
            words[i][right] ^= words[i][left];
            words[i][left] ^= words[i][right];
            ++left;
            --right;
        } while (left < right);
    }
}

// FUNCTION: 0x00A0C7E0
void FxAnim::FindBounds()
{
    startTime = 3.4028234663852886e+38f;
    endTime = 1.1754943508222875e-38f;
    float low = 0.0f, high = 0.0f;
    unsigned count = curves.count;

    for (unsigned i = 0; i < count; ++i)
    {
        curves.data[i].GetRange(&low, &high);
        float a = low < startTime ? low : startTime;
        startTime = a;
        float b = high > endTime ? high : endTime;
        endTime = b;
    }
    if (3.4028234663852886e+38 == startTime && 1.1754943508222875e-38 == endTime)
    {
        startTime = 0.0f;
        endTime = 1.0f;
    }
}

// FUNCTION: 0x00A0C8B0
void ConstructAtFxName(FxName *name)
{
    new (name) FxName;
}

// FUNCTION: 0x00A0C900
void FxArchive::SerializePODArray(void *buf, unsigned int count)
{
    if (active)
    {
        bool writing = (mode == 4 || mode == 2 || mode == 3);
        if (writing)
        {
            if (byteOrder == 1)
            {
                ByteSwap32Array(buf, count);
            }
            store->vf14(buf, count * 4);
        }
        else
        {
            store->vfunction5(buf, count * 4);
        }
        if (byteOrder == 1)
        {
            ByteSwap32Array(buf, count);
        }
    }
}

static __forceinline void ClearAnimArray(FxArrayFields<FxAnim> &array)
{
    FxAnim *end = array.data + array.count;
    for (FxAnim *element = array.data; element != end; ++element)
        if (element)
            element->~FxAnim();
    FxFree(array.data, array.capacity * sizeof(*array.data));
    array.data = 0;
    array.count = 0;
    array.capacity = 0;
}

FxArrayStorage<FxAnim>::~FxArrayStorage()
{
    ClearAnimArray(*this);
}

template <> inline FxArray<FxAnim>::~FxArray()
{
}

// FUNCTION: 0x00A0C980
template <> void FxArray<FxAnim>::Clear()
{
    ClearAnimArray(*this);
}

// FUNCTION: 0x00A0C9E0
template <> FxArray<FxAnimCurve>::FxArray(const FxArray &other) : FxArrayStorage<FxAnimCurve>(&other)
{
    while (count < other.count)
    {
        const FxAnimCurve *source = other.data + count;
        FxAnimCurve *destination = data + count;
        ::new (destination) FxAnimCurve(*source);
        ++count;
    }
}

static inline void SerializeAnimCurve(FxAnimCurve *element, FxArchive &arc)
{
    element->Serialize(arc);
}

static inline void SwapAnimUint(unsigned int &a, unsigned int &b)
{
    unsigned int tmp = a;
    a = b;
    b = tmp;
}

// FUNCTION: 0x00A0CA90
template <> FxArchive &FxArray<FxAnimCurve>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned int version = 0;
        arc.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeAnimCurve(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxAnimCurve *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxAnimCurve(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxAnimCurve *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        SwapAnimUint(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
}

// FUNCTION: 0x00A0CBF0
template <> void FxArray<FxClass *>::Clear()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0CC20
FxAnimGroup::~FxAnimGroup()
{
}

// FUNCTION: 0x00A0CC80
FxAnimGroup::FxAnimGroup() : anims(0)
{
}

// FUNCTION: 0x00A0CCD0 OC3Ent::Face::FxAnimGroup::`scalar deleting destructor'

// FUNCTION: 0x00A0CCF0
template <> void FxArray<FxAnim::NamedValue>::Clear()
{
    FxAnim::NamedValue *end = data + count;
    for (FxAnim::NamedValue *element = data; element != end; ++element)
        if (element)
            element->name.FxName::~FxName();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <>
__forceinline FxArray<FxAnim::NamedValue>::FxArray(unsigned int reserve) : FxArrayStorage<FxAnim::NamedValue>(reserve)
{
}

// FUNCTION: 0x00A0CD40
template <> FxArray<FxAnimBoneWeight>::FxArray(const FxArray &other) : FxArrayStorage<FxAnimBoneWeight>(&other)
{
    for (; count < other.count;)
    {
        const FxAnimBoneWeight *s = other.data + count;
        FxAnimBoneWeight *d = data + count;
        new (d) FxAnimBoneWeight(*s);
        ++count;
    }
}

static __forceinline void SerializeBoneWeight(FxArchive &archive, FxAnim::NamedValue &bone)
{
    archive.SerializeClassVersion("FxAnimBoneWeight", 1, 0);
    (archive << bone.name).operator<<(bone.value);
}

// FUNCTION: 0x00A0CE00
template <> FxArchive &FxArray<FxAnim::NamedValue>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        archive.operator<<(version.value);
    }
    unsigned int length = count;
    archive.operator<<(length);
    bool saving = archive.mode == 4 || archive.mode == 2 || archive.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeBoneWeight(archive, data[i]);
    }
    if (!saving)
    {
        FxArray pending(length);
        for (unsigned int i = 0; i < length; ++i)
        {
            FxAnim::NamedValue *current = pending.data + i;
            ConstructAtFxName(&current->name);
            SerializeBoneWeight(archive, *current);
        }
        FxAnim::NamedValue *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        FxSwap(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return archive;
}

// FUNCTION: 0x00A0CFA0
FxObject *FUN_00A0CFA0()
{
    return new FxAnimGroup;
}

// FUNCTION: 0x00A0D010
template <> inline FxArray<FxAnimBoneWeight>::~FxArray()
{
}

// FUNCTION: 0x00A0D020
FxAnim::FxAnim(const FxAnim &other)
    : FxNamedObject(other), FxDataContainer(other), curves(other.curves), startTime(other.startTime),
      endTime(other.endTime), fadeInTime(other.fadeInTime), fadeOutTime(other.fadeOutTime), values(other.values),
      audioAssetPath(other.audioAssetPath.buf), audioAssetName(other.audioAssetName.buf),
      audioAssetIndex(other.audioAssetIndex), audioAssetPointer(other.audioAssetPointer)
{
}

// FUNCTION: 0x00A0D0F0
FxAnim::~FxAnim()
{
}

// FUNCTION: 0x00A0D1A0
FxClass *FUN_00A0D1A0()
{
    return new FxClass("FxAnimGroup", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxAnimGroup), FUN_00A0CFA0);
}

// FUNCTION: 0x00A0D230
FxClass *FxAnimGroup::vf00()
{
    FxClass *type = g_fxAnimGroupClass;
    if (!type)
        g_fxAnimGroupClass = type = FUN_00A0D1A0();
    return type;
}

// FUNCTION: 0x00A0D250
void FxAnimGroup::vf04()
{
    FxClass *type = g_fxAnimGroupClass;
    if (!type)
        g_fxAnimGroupClass = type = FUN_00A0D1A0();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A0D270
FxAnim::FxAnim()
    : startTime(0.0f), endTime(1.0f), fadeInTime(0.16f), fadeOutTime(0.22f), audioAssetIndex(-1), audioAssetPointer(0)
{
}

// FUNCTION: 0x00A0D310 OC3Ent::Face::FxAnim::`scalar deleting destructor'

template <> __forceinline FxArray<unsigned>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    capacity = count = 0;
}

template <> void FxArray<unsigned>::PushBack(const unsigned &value)
{
    if (count >= capacity)
    {
        struct Growth
        {
            unsigned capacity;
            unsigned count;
        } temp;
        unsigned *storage;
        if (capacity == 0)
            temp.capacity = 1;
        else
        {
            temp.capacity = capacity * 2;
            if (!temp.capacity)
            {
                storage = 0;
                goto copyElements;
            }
        }
        storage = (unsigned *)FxAlloc(temp.capacity * 4);
    copyElements:
        temp.count = 0;
        for (; temp.count < count; ++temp.count)
        {
            unsigned *dest = storage + temp.count;
            if (dest)
                *dest = data[temp.count];
        }
        unsigned *dest = storage + temp.count;
        if (dest)
            *dest = value;
        unsigned *old = data;
        data = storage;
        unsigned oldCapacity = capacity;
        (volatile unsigned &)capacity = temp.capacity;
        (volatile unsigned &)count = temp.count + 1;
        FxFree(old, oldCapacity * 4);
    }
    else
    {
        unsigned *p = data + count;
        if (p)
            *p = value;
        ++count;
    }
}

template <> inline FxArray<unsigned int>::FxArray(DefaultConstruct)
{
    data = 0;
    capacity = 0;
    count = 0;
}

// FUNCTION: 0x00A0D330
void FxAnim::Serialize(FxArchive &archive)
{
    FxArchive *ar = &archive;
    FxNamedObject::Serialize(archive);
    unsigned short version = ar->SerializeClassVersion("FxAnim", 0, 0);
    bool saving;
    if (ar->mode == 4)
        saving = true;
    else if (ar->mode == 2 || ar->mode == 3)
        saving = true;
    else
        saving = false;
    if (saving)
    {
        curves.Serialize(archive);
        unsigned n = curves.count, total = 0;
        FxArray<unsigned> counts;
        counts.Reserve(n);
        for (unsigned i = 0; i < n; i++)
        {
            const unsigned c = curves.data[i].keys.count;
            counts.PushBack(c);
            total += c;
        }
        ar->operator<<(total);
        if (total > 0)
        {
            float *values = (float *)FxAlloc(total * 16);
            unsigned k = 0;
            unsigned i = 0;
            if (i < n)
            {
                unsigned *count = counts.data;
                do
                {
                    for (unsigned j = 0; j < *count; j++)
                    {
                        const FxAnimCurve::Key &key = curves.data[i].keys.data[j];
                        values[k++] = key.time;
                        values[k++] = key.value;
                        values[k++] = key.inSlope;
                        values[k++] = key.outSlope;
                    }
                    ++count;
                } while (++i < n);
            }
            ar->SerializePODArray(values, total * 4);
            counts.Serialize(archive);
            FxFree(values, total * 16);
        }
        FxArchive *a = &ar->operator<<(fadeInTime).operator<<(fadeOutTime);
        a = &values.Serialize(*a);
        a = audioAssetPath.Serialize(a);
        audioAssetName.Serialize(a)->operator<<(reinterpret_cast<unsigned &>(audioAssetIndex));
    }
    else
    {
        if (version < 4)
        {
            unsigned v;
            ar->operator<<(v);
        }
        curves.Serialize(archive);
        if (version >= 6)
        {
            unsigned total;
            ar->operator<<(total);
            if (total > 0)
            {
                float *values = (float *)FxAlloc(total * 16);
                ar->SerializePODArray(values, total * 4);
                FxArray<unsigned> counts;
                counts.Serialize(archive);
                unsigned n = curves.count, k = 0;
                for (unsigned i = 0; i < n; i++)
                {
                    _ReadWriteBarrier();
                    curves.data[i].InsertKeys(values + k, counts.data[i]);
                    k += counts.data[i] * 4;
                }
                FxFree(values, total * 16);
            }
        }
        if (version < 5)
        {
            unsigned a = 0, b = 0;
            ar->operator<<(reinterpret_cast<unsigned short &>(a)).operator<<(b);
        }
        ar->operator<<(fadeInTime).operator<<(fadeOutTime);
        if (version >= 2)
            values.Serialize(archive);
        if (version >= 1)
        {
            audioAssetName.Serialize(audioAssetPath.Serialize(ar));
        }
        if (version >= 3)
            ar->operator<<(reinterpret_cast<unsigned &>(audioAssetIndex));
        FindBounds();
    }
}

// FUNCTION: 0x00A0D6C0
template <> FxArray<FxAnim>::FxArray(const FxArray &other) : FxArrayStorage<FxAnim>(&other)
{
    while (count < other.count)
    {
        const FxAnim *source = other.data + count;
        FxAnim *destination = data + count;
        ::new (destination) FxAnim(*source);
        ++count;
    }
}

// FUNCTION: 0x00A0D770
template <> FxArray<FxAnim> &FxArray<FxAnim>::operator=(const FxArray &other)
{
    FxArray replacement(other);
    FxSwap(data, replacement.data);
    FxSwap(capacity, replacement.capacity);
    FxSwap(count, replacement.count);
    return *this;
}

// FUNCTION: 0x00A0D7C0
void ConstructAtFxAnim(FxAnim *object)
{
    new (object) FxAnim;
}

// FUNCTION: 0x00A0D810
FxObject *FUN_00A0D810()
{
    return new FxAnim;
}

// FUNCTION: 0x00A0D880
FxClass *FUN_00A0D880()
{
    return new FxClass("FxAnim", 6,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxAnim), FUN_00A0D810);
}

// FUNCTION: 0x00A0D910
FxAnimGroup::FxAnimGroup(const FxAnimGroup &other) : FxNamedObject(other), anims(other.anims)
{
}

// FUNCTION: 0x00A0D980
FxAnimGroup &FxAnimGroup::operator=(const FxAnimGroup &other)
{
    if (this != &other)
    {
        FxNamedObject::operator=(other);
        anims = other.anims;
    }
    return *this;
}

// FUNCTION: 0x00A0D9B0
template <> FxArchive &FxArray<FxAnim>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        arc.operator<<(version.value);
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxAnim *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxAnim(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxAnim *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        FxSwap(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
}

// FUNCTION: 0x00A0DB10
FxClass *FxAnim::vf00()
{
    FxClass *type = g_fxAnimClass;
    if (!type)
        g_fxAnimClass = type = FUN_00A0D880();
    return type;
}

// FUNCTION: 0x00A0DB30
void FxAnim::vf04()
{
    FxClass *type = g_fxAnimClass;
    if (!type)
        g_fxAnimClass = type = FUN_00A0D880();
    type->GetCurrentVersion();
}
// FUNCTION: 0x00A0DB50
void FxAnimGroup::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    arc.SerializeClassVersion("FxAnimGroup", 0, 0);
    anims.Serialize(arc);
}

// Folded with the user-property array cleanup at 0x00A140E0.
template <> void FxArray<FxAnimCurve>::Clear()
{
    FxAnimCurve *end = data + count;
    for (FxAnimCurve *curve = data; curve != end; ++curve)
    {
        if (curve)
            curve->~FxAnimCurve();
    }
    FxFree(data, capacity * sizeof(FxAnimCurve));
    data = 0;
    count = 0;
    capacity = 0;
}

} // namespace Face
} // namespace OC3Ent

OC3Ent::Face::FxName OC3Ent::Face::FxAnimGroup::Default;
