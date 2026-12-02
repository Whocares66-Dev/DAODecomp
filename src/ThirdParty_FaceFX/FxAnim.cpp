#include <intrin.h>
#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{

extern const double DAT_00B57368;

extern FxClass *DAT_00C4BD54;
extern FxClass *DAT_00C4BDA4;
FxClass *FUN_00A12DC0();

void ConstructAtFxAnimCurve(FxAnimCurve *curve);

template <class T> static __forceinline void SerializeCurve(T *element, FxArchive &archive)
{
    element->Serialize(archive);
}

template <> __forceinline FxArray<FxAnimCurve>::FxArray(unsigned int length) : FxArrayStorage<FxAnimCurve>(length)
{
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

// FUNCTION: 0x00A0C7E0
void FxAnim::FUN_00A0C7E0()
{
    unk18 = 3.4028234663852886e+38f;
    unk1C = 1.1754943508222875e-38f;
    float low = 0.0f, high = 0.0f;
    unsigned count = curves.count;

    for (unsigned i = 0; i < count; ++i)
    {
        curves.data[i].GetRange(&low, &high);
        float a = low < unk18 ? low : unk18;
        unk18 = a;
        float b = high > unk1C ? high : unk1C;
        unk1C = b;
    }
    if (unk18 == 3.4028234663852886e+38 && unk1C == DAT_00B57368)
    {
        unk18 = 0.0f;
        unk1C = 1.0f;
    }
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

// FUNCTION: 0x00A0CA90
template <> FxArchive &FxArray<FxAnimCurve>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned int version = 0;
        arc.FUN_00A0E2E0(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.FUN_00A0E350(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeCurve(data + i, arc);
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
        FxSwap(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
}

template <> inline FxArray<FxAnimCurve>::~FxArray()
{
}

// FUNCTION: 0x00A0D020
FxAnim::FxAnim(const FxAnim &other)
    : FxNamedObject(other), FxDataContainer(other), curves(other.curves), unk18(other.unk18), unk1C(other.unk1C),
      unk20(other.unk20), unk24(other.unk24), values(other.values), unk34(other.unk34.buf), unk40(other.unk40.buf),
      unk4C(other.unk4C), unk50(other.unk50)
{
}

// FUNCTION: 0x00A0D0F0
FxAnim::~FxAnim()
{
}

// FUNCTION: 0x00A0D270
FxAnim::FxAnim() : unk18(0.0f), unk1C(1.0f), unk20(0.16f), unk24(0.22f), unk4C(-1), unk50(0)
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

// FUNCTION: 0x00A0D330
void FxAnim::Serialize(FxArchive &archive)
{
    FxArchive *ar = &archive;
    FxNamedObject::Serialize(archive);
    unsigned short version = ar->FUN_00A0F520("FxAnim", 0, 0);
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
        ar->FUN_00A0E350(total);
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
            ar->FUN_00A0C900(values, total * 4);
            counts.Serialize(archive);
            FxFree(values, total * 16);
        }
        FxArchive *a = &ar->FUN_00A0E3C0(unk20).FUN_00A0E3C0(unk24);
        a = &values.Serialize(*a);
        a = unk34.FUN_00A08E60(a);
        unk40.FUN_00A08E60(a)->FUN_00A0E350(reinterpret_cast<unsigned &>(unk4C));
    }
    else
    {
        if (version < 4)
        {
            unsigned v;
            ar->FUN_00A0E350(v);
        }
        curves.Serialize(archive);
        if (version >= 6)
        {
            unsigned total;
            ar->FUN_00A0E350(total);
            if (total > 0)
            {
                float *values = (float *)FxAlloc(total * 16);
                ar->FUN_00A0C900(values, total * 4);
                FxArray<unsigned> counts;
                counts.Serialize(archive);
                unsigned n = curves.count, k = 0;
                for (unsigned i = 0; i < n; i++)
                {
                    _ReadWriteBarrier();
                    curves.data[i].FUN_00A16FB0(values + k, counts.data[i]);
                    k += counts.data[i] * 4;
                }
                FxFree(values, total * 16);
            }
        }
        if (version < 5)
        {
            unsigned a = 0, b = 0;
            ar->FUN_00A0E2E0(reinterpret_cast<unsigned short &>(a)).FUN_00A0E350(b);
        }
        ar->FUN_00A0E3C0(unk20).FUN_00A0E3C0(unk24);
        if (version >= 2)
            values.Serialize(archive);
        if (version >= 1)
        {
            unk40.FUN_00A08E60(unk34.FUN_00A08E60(ar));
        }
        if (version >= 3)
            ar->FUN_00A0E350(reinterpret_cast<unsigned &>(unk4C));
        FUN_00A0C7E0();
    }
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
    return new FxClass("FxAnim", 6, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = FUN_00A12DC0()), sizeof(FxAnim),
                       FUN_00A0D810);
}

// FUNCTION: 0x00A0DB10
FxClass *FxAnim::vf00()
{
    FxClass *type = DAT_00C4BD54;
    if (!type)
        DAT_00C4BD54 = type = FUN_00A0D880();
    return type;
}

// FUNCTION: 0x00A0DB30
void FxAnim::vf04()
{
    FxClass *type = DAT_00C4BD54;
    if (!type)
        DAT_00C4BD54 = type = FUN_00A0D880();
    type->GetCurrentVersion();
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
