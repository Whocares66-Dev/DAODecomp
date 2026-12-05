#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A0F000
template <> inline FxArray<FxArchive::NameEntry>::~FxArray()
{
    Clear();
}

template <> __forceinline FxArray<FxObject *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> __forceinline FxArray<FxArchive::Directory::ObjectReference *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0F790 OC3Ent::Face::FxArchive::NameDirectory::~NameDirectory

// FUNCTION: 0x00A0F850
FxArchive::Directory::~Directory()
{
}

} // namespace Face
} // namespace OC3Ent
