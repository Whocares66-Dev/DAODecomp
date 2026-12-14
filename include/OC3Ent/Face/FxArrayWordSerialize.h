#pragma once

#include "OC3Ent/Face/FxArraySerialize.h"

namespace OC3Ent
{
namespace Face
{
// The 32-bit POD arrays share the archive's bulk transfer path.
template <class T> FxArchive &FxArray<T>::Serialize(FxArchive &archive)
{
    unsigned length;
    SerializeArrayLength(archive, count, length);
    if (archive.IsSaving())
    {
        archive.SerializePODArray(data, length);
    }
    else
    {
        FxArray pending(length);
        archive.SerializePODArray(pending.data, length);
        pending.count = length;
        Swap(pending);
    }
    return archive;
}
} // namespace Face
} // namespace OC3Ent
