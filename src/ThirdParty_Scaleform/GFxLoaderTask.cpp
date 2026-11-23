#include "../../include/GFxLoaderTask.h"

void __fastcall FUN_00913540(char*, void*, int);

// Constructs a loader task, retains its owner, and registers it.
// FUNCTION: 0x009142A0
GFxLoaderTask::GFxLoaderTask(UnkOwner* owner, int value) throw()
    : GFxTask(value), loadStates(owner)
{
    typedef void (__thiscall *RegisterTask)(void*, GFxLoaderTask*);
    ((RegisterTask)FUN_00913540)(reinterpret_cast<UnkOwner*>(loadStates.Get())->unk3C, this);
}

// Removes the task from its manager and releases its owner.
// FUNCTION: 0x00914300
GFxLoaderTask::~GFxLoaderTask() throw() {
    reinterpret_cast<UnkOwner*>(loadStates.Get())->unk3C->FUN_00913590(this);
    if (loadStates)
        reinterpret_cast<UnkOwner*>(loadStates.Get())->unk8->release(
            reinterpret_cast<UnkOwner*>(loadStates.Get()), 0);
}
