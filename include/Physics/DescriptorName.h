#pragma once

namespace Physics
{
// PhysX exposes descriptor names as const char *. These callers allocate a
// writable buffer before copying the name.
static inline char *WritableDescriptorName(const char *&name)
{
    return const_cast<char *>(name);
}

} // namespace Physics
