#pragma once
#include <d3d9.h>

namespace D3DDriver
{
inline unsigned ToLockFlags(unsigned flags)
{
    return ((flags & 1) ? D3DLOCK_DISCARD : 0) | ((flags & 2) ? D3DLOCK_READONLY : 0) |
           ((flags & 4) ? D3DLOCK_DONOTWAIT : 0) | ((flags & 8) ? D3DLOCK_NO_DIRTY_UPDATE : 0) |
           ((flags & 0x10) ? D3DLOCK_NOOVERWRITE : 0) | ((flags & 0x20) ? D3DLOCK_NOSYSLOCK : 0);
}
} // namespace D3DDriver
