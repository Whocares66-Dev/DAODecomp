// FxArray<T> members that the original emitted from FaceFX's header templates in the FxArchive and FxBone
// objects (0x00A0EAB0, 0x00A0EB00 and 0x00A14BB0 sit in those objects' runs), kept apart: defined in those units,
// the archive's name-entry Serialize 0x00A0ECA0 and FxBone's CreateObject 0x00A149D0 compile differently.
// Also the hash-bucket appends folded with FxArray<FxUnknown_00A09060::Entry>::PushBack (0x00A15D40): defined in
// FxCompiledFaceGraph.cpp they change FxCompiledFaceGraphHash::Insert, which then no longer folds with
// FxFaceGraphNodeHash::Insert at 0x00A16010 (a name split in the measuring link).
#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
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

template <class T> static __forceinline void ConstructInline(T *destination, const T &source)
{
    new (destination) T(&source);
}

template <> __forceinline FxArray<FxUnknown_00A09060::Entry>::FxArray(unsigned length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxUnknown_00A09060::Entry *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<FxUnknown_00A09060::Entry>::~FxArray()
{
    FxArray<FxUnknown_00A09060::Entry>::DestroyRange16(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

void ConstructInternedNameEntry(FxUnknown_00A09060::Entry *storage, const FxUnknown_00A09060::Entry *source);

static __forceinline void PushBackHashEntry(FxArray<FxUnknown_00A09060::Entry> &array,
                                            const FxUnknown_00A09060::Entry &entry)
{
    if (array.count >= array.capacity)
    {
        unsigned length = array.capacity == 0 ? 1 : array.capacity * 2;
        FxArray<FxUnknown_00A09060::Entry> replacement(length);
        while (replacement.count < array.count)
        {
            ConstructInline(replacement.data + replacement.count, array.data[replacement.count]);
            ++replacement.count;
        }
        ConstructInternedNameEntry(replacement.data + replacement.count, &entry);
        ++replacement.count;
        FxSwap(array.data, replacement.data);
        FxSwap(array.capacity, replacement.capacity);
        FxSwap(array.count, replacement.count);
    }
    else
    {
        ConstructInternedNameEntry(array.data + array.count, &entry);
        ++array.count;
    }
}

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
void FxCompiledHashBucket::PushBack(const FxCompiledHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      *reinterpret_cast<const FxUnknown_00A09060::Entry *>(&entry));
}

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
template <> __declspec(noalias) void FxArray<FxFaceGraphNodeHashEntry>::PushBack(const FxFaceGraphNodeHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      *reinterpret_cast<const FxUnknown_00A09060::Entry *>(&entry));
}

} // namespace Face
} // namespace OC3Ent
