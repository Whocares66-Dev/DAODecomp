#pragma once

// GraphicsDriver lock flags for buffers and textures, translated by D3DDriver::ToLockFlags.
namespace Graphics
{
enum LockFlags
{
    LockDiscard = 1,
    LockReadOnly = 2,
    LockDoNotWait = 4,
    LockNoDirtyUpdate = 8,
    LockNoOverwrite = 0x10,
    LockNoSysLock = 0x20
};
} // namespace Graphics
