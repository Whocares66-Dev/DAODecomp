#pragma once
#include "Graphics/LockFlags.h"
#include <d3d9.h>

namespace D3DDriver
{
inline unsigned ToLockFlags(unsigned flags)
{
    return ((flags & Graphics::LockDiscard) ? D3DLOCK_DISCARD : 0) |
           ((flags & Graphics::LockReadOnly) ? D3DLOCK_READONLY : 0) |
           ((flags & Graphics::LockDoNotWait) ? D3DLOCK_DONOTWAIT : 0) |
           ((flags & Graphics::LockNoDirtyUpdate) ? D3DLOCK_NO_DIRTY_UPDATE : 0) |
           ((flags & Graphics::LockNoOverwrite) ? D3DLOCK_NOOVERWRITE : 0) |
           ((flags & Graphics::LockNoSysLock) ? D3DLOCK_NOSYSLOCK : 0);
}
} // namespace D3DDriver
