#pragma once
namespace ECBase { class ECString; }
// RimRefCount: free functions (no this, no vftable, no RTTI; cdecl) that
// reference-count a rim slot given its name (a FormPackage slot); signatures
// from the matched definitions (src/*/0x00706D50, 0x00706D90).
namespace RimRefCount
{
void Acquire(ECBase::ECString *name); // 0x00706D50
void Release(ECBase::ECString *name); // 0x00706D90
} // namespace RimRefCount
