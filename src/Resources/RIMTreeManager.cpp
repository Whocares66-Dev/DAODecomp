#include "PCH/ResourcesPCH.h"
#include "RIMTreeManager.h"
#include "Gff4/StructReader.h"

#include "ECResMan/ResMan.h"
#include <stddef.h>

namespace ECMemory
{
}

namespace
{
typedef RIMTreeManager StdLayoutClass0;
typedef char StdOffset0_rootTree[offsetof(StdLayoutClass0, rootTree) == 0x8 ? 1 : -1];
typedef char StdOffset0_loadedTrees[offsetof(StdLayoutClass0, loadedTrees) == 0xC ? 1 : -1];
typedef char StdOffset0_loadingTrees[offsetof(StdLayoutClass0, loadingTrees) == 0x1C ? 1 : -1];
typedef char StdOffset0_queuedTrees[offsetof(StdLayoutClass0, queuedTrees) == 0x2C ? 1 : -1];
typedef char StdOffset0_unloadingTrees[offsetof(StdLayoutClass0, unloadingTrees) == 0x3C ? 1 : -1];
typedef char StdOffset0_unloadTimer[offsetof(StdLayoutClass0, unloadTimer) == 0x4C ? 1 : -1];
typedef char StdOffset0_childTrees[offsetof(StdLayoutClass0, childTrees) == 0x50 ? 1 : -1];
} // namespace

// From src/Resources/0x005D8290_RIMTreeManager_RIMTreeManager.cpp
// FUNCTION: 0x005D8290
RIMTreeManager::~RIMTreeManager()
{
    Clear();
}

// Observable's constructor is inline in the exe (observers = 0); the base is
// copy-built from the cleared object
// From src/Resources/0x005DAEB0_RIMTreeManager_RIMTreeManager.cpp
// FUNCTION: 0x005DAEB0
RIMTreeManager::RIMTreeManager() : Messages::Observable(), rootTree(0), unloadTimer(0.0)
{
}

// FindNode calls empty() out of line (0x0086BEE0, folded with
// std::vector<void*>::empty).
template __declspec(noinline) bool std::vector<RIMTree *>::empty() const;

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void RimLoadedMessage::vf1C(int, int)
{
}

void RimUnloadedMessage::vf1C(int, int)
{
}

void RimLoadedMessage::vf20(int, int, int, int)
{
}

void RimUnloadedMessage::vf20(int, int, int, int)
{
}

void RimLoadedMessage::vf24(int, int)
{
}

void RimUnloadedMessage::vf24(int, int)
{
}

void RimLoadedMessage::vf28(int)
{
}

void RimUnloadedMessage::vf28(int)
{
}
