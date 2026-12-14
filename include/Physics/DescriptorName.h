#pragma once
#include <string.h>
#include "ECBase/ECString.h"

namespace Physics
{
// PhysX exposes descriptor names as const char *. These callers allocate a
// writable buffer before copying the name.
static inline char *WritableDescriptorName(const char *&name)
{
    return const_cast<char *>(name);
}

template <class String> static inline void CopyName(const char *&name, const String &source)
{
    strcpy(WritableDescriptorName(name), source.c_str());
}

template <class Descriptor>
static inline void CopyDescriptorName(Descriptor &desc, const ECBase::PoolCharString &source)
{
    CopyName(desc.name, source);
}

} // namespace Physics
