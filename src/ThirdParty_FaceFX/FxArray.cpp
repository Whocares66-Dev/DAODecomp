// FxArray<T> members that the original emitted from FaceFX's header templates in the FxArchive and FxBone
// objects (0x00A0EAB0, 0x00A0EB00 and 0x00A14BB0 sit in those objects' runs), kept apart: defined in those units,
// the archive's name-entry Serialize 0x00A0ECA0 and FxBone's CreateObject 0x00A149D0 compile differently.
#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBone.h"
#include <new>
#include <intrin.h>

namespace OC3Ent
{
namespace Face
{

template <> inline FxArray<FxArchive::NameEntry>::~FxArray()
{
    Clear();
}

// FUNCTION: 0x00A0EAB0
template <> void FxArray<FxArchive::NameEntry>::Clear()
{
    FxArchive::NameEntry *end = data + count;
    for (FxArchive::NameEntry *entry = data; entry != end; ++entry)
        if (entry)
            entry->~NameEntry();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

void ConstructArchiveNameEntry(FxArchive::NameEntry *destination, const FxArchive::NameEntry &source);

static __forceinline void CopyArchiveNameEntry(FxArchive::NameEntry *destination, const FxArchive::NameEntry &source)
{
    new (destination) FxArchive::NameEntry(&source);
}

// FUNCTION: 0x00A0EB00
template <> void FxArray<FxArchive::NameEntry>::PushBack(const FxArchive::NameEntry &value)
{
    if (count >= capacity)
    {
        unsigned n;
        FxArray tmp(capacity, n);
        for (; tmp.count < count; ++tmp.count)
        {
            _ReadWriteBarrier();
            CopyArchiveNameEntry(&tmp.data[tmp.count], data[tmp.count]);
        }
        ConstructArchiveNameEntry(&tmp.data[tmp.count], value);
        FxArchive::NameEntry *p = data;
        (FxArchive::NameEntry *volatile &)data = tmp.data;
        (FxArchive::NameEntry *volatile &)tmp.data = p;
        unsigned c = capacity;
        (unsigned volatile &)capacity = n;
        (unsigned volatile &)tmp.capacity = c;
        unsigned s = count;
        count = tmp.count + 1;
        tmp.count = s;
    }
    else
    {
        ConstructArchiveNameEntry(&data[count], value);
        ++count;
    }
}

// FUNCTION: 0x00A14BB0
void ConstructAtFxBone(FxBone *bone)
{
    new (bone) FxBone;
}

} // namespace Face
} // namespace OC3Ent
