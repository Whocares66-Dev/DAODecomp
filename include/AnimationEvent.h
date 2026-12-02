#pragma once

class AnimationEvent
{
  public:
    int GetAnimationId();
    char pad_0000[0x14];   // +0x0 unproven
    int ownerId;           // +0x14: TakeEventsFor 0x0080F380 compares it with the owner id
    const wchar_t *name18; // +0x18 own, 1 files; also: wchar_t* name18
                           // (structs.csv, 1 files)
};
