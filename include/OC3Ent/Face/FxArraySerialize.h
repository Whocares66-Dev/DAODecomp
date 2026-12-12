#pragma once

#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{
// Pre-1700 archives stored a version word before the array length.
inline void SerializeArrayLength(FxArchive &arc, const unsigned int &count, unsigned int &length)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned short version = 0;
        arc << version;
    }
    length = count;
    arc << length;
}

// Object arrays load into fresh storage and replace the old elements after the last read.
template <class Array, class T>
__forceinline FxArchive &SerializeObjectArray(Array &array, FxArchive &arc, const unsigned int &length,
                                              void (*construct)(T *))
{
    if (arc.IsSaving())
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeArrayElement(array.data + i, arc);
    }
    else
    {
        Array pending(length);
        for (unsigned int i = 0; i < length; ++i)
        {
            T *item = pending.data + i;
            construct(item);
            SerializeArrayElement(item, arc);
        }
        pending.count = length;
        array.Swap(pending);
    }
    return arc;
}
} // namespace Face
} // namespace OC3Ent
