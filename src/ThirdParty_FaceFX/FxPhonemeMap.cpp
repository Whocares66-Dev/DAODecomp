#include "dao_vc8_intrin.h"
#include <new>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxPhonemeMap.h"

namespace OC3Ent
{
namespace Face
{

static __forceinline void SerializeRecord(FxArchive &arc, FxPhonemeMap::Record &entry)
{
    unsigned int phoneme = entry.phoneme;
    (arc.operator<<(phoneme) << entry.name).operator<<(entry.weight);
    entry.phoneme = phoneme;
}

template <> __forceinline FxArray<FxPhonemeMap::Record>::FxArray(unsigned int reserved)
{
    if (reserved == 0)
        data = 0;
    else
        data = static_cast<FxPhonemeMap::Record *>(FxAlloc(reserved * sizeof(*data)));
    capacity = reserved;
    count = 0;
}

template <> __forceinline FxArray<FxName>::FxArray(unsigned int reserved)
{
    if (reserved == 0)
        data = 0;
    else
        data = static_cast<FxName *>(FxAlloc(reserved * sizeof(*data)));
    capacity = reserved;
    count = 0;
}

void ConstructAtFxName(FxName *name);

template <class T> static __forceinline void SwapStorage(T *&left, T *&right)
{
    T *saved = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = saved;
}

extern FxClass *g_fxObjectClass;

FxClass *g_fxPhonemeMapClass;

// FUNCTION: 0x00A17300
void ConstructAtPhonemeMapRecord(FxPhonemeMap::Record *record)
{
    new (record) FxPhonemeMap::Record;
}

// FUNCTION: 0x00A17350
template <> void FxArray<FxPhonemeMap::Record>::Clear()
{
    FxPhonemeMap::Record *end = data + count;
    for (FxPhonemeMap::Record *record = data; record != end; ++record)
    {
        if (record)
            record->FxPhonemeMap::Record::~Record();
    }
    FxFree(data, capacity * sizeof(FxPhonemeMap::Record));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A17720
template <> inline FxArray<FxPhonemeMap::Record>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A173B0
template <> FxArray<FxName>::~FxArray()
{
    FxName *end = data + count;
    for (FxName *name = data; name != end; ++name)
    {
        if (name)
            name->FxName::~FxName();
    }
    FxFree(data, capacity * sizeof(FxName));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A17400
template <> FxArchive &FxArray<FxPhonemeMap::Record>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned version = 0;
        arc.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeRecord(arc, data[i]);
    }
    if (!saving)
    {
        FxArray temporary(length);
        if (length > 0)
        {
            FxPhonemeMap::Record *current = temporary.data;
            unsigned int i = 0;
            do
            {
                ConstructAtPhonemeMapRecord(current);
                SerializeRecord(arc, *current);
                ++i;
                ++current;
            } while (i < length);
        }
        SwapStorage(data, temporary.data);
        FxSwap(capacity, temporary.capacity);
        unsigned int oldCount = count;
        count = length;
        temporary.count = oldCount;
    }
    return arc;
}

// FUNCTION: 0x00A175C0
template <> FxArchive &FxArray<FxName>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned version = 0;
        arc.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            arc << data[i];
    }
    if (!saving)
    {
        FxArray temporary(length);
        if (length > 0)
        {
            FxName *current = temporary.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxName(current);
                arc << *current;
                ++i;
                ++current;
            } while (i < length);
        }
        SwapStorage(data, temporary.data);
        FxSwap(capacity, temporary.capacity);
        unsigned int oldCount = count;
        count = length;
        temporary.count = oldCount;
    }
    return arc;
}

// FUNCTION: 0x00A17730
FxPhonemeMap::~FxPhonemeMap()
{
}

// FUNCTION: 0x00A177A0
FxPhonemeMap::FxPhonemeMap() : records(0), names(0)
{
}

// FUNCTION: 0x00A17800 OC3Ent::Face::FxPhonemeMap::`scalar deleting destructor'

// FUNCTION: 0x00A17820
void FxPhonemeMap::Serialize(FxArchive &arc)
{
    FxObject::Serialize(arc);
    arc.SerializeClassVersion("FxPhonemeMap", 0, 0);
    names.Serialize(records.Serialize(arc));
}

// FUNCTION: 0x00A17860
FxObject *CreatePhonemeMap()
{
    return new FxPhonemeMap;
}

// FUNCTION: 0x00A178D0
FxClass *FxPhonemeMap::ConstructClassDesc()
{
    return new FxClass("FxPhonemeMap", 0,
                       g_fxObjectClass ? g_fxObjectClass : (g_fxObjectClass = FxObject::ConstructClassDesc()),
                       sizeof(FxPhonemeMap), CreatePhonemeMap);
}

// FUNCTION: 0x00A17960
FxClass *FxPhonemeMap::vf00()
{
    FxClass *type = g_fxPhonemeMapClass;
    if (!type)
        g_fxPhonemeMapClass = type = FxPhonemeMap::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A17980
void FxPhonemeMap::vf04()
{
    FxClass *type = g_fxPhonemeMapClass;
    if (!type)
        g_fxPhonemeMapClass = type = FxPhonemeMap::ConstructClassDesc();
    type->GetCurrentVersion();
}

} // namespace Face
} // namespace OC3Ent
