#include "../../include/GFxLoaderTask.h"

void __fastcall FUN_00913540(char*, void*, int);

// Constructs a loader task, retains its owner, and registers it.
// FUNCTION: 0x009142A0
GFxLoaderTask::GFxLoaderTask(UnkOwner* owner, int value) throw()
    : GFxTask(value), unk18(owner)
{
    typedef void (__thiscall *RegisterTask)(void*, GFxLoaderTask*);
    ((RegisterTask)FUN_00913540)(unk18->unk3C, this);
}

// Removes the task from its manager and releases its owner.
// FUNCTION: 0x00914300
GFxLoaderTask::~GFxLoaderTask() throw() {
    unk18->unk3C->FUN_00913590(this);
    if (unk18) unk18->unk8->release(unk18, 0);
}
