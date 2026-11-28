#pragma once

class AnimationEvent
{
  public:
    int GetAnimationId();
    char pad_0000[0x18];   // +0x0 unproven
    const wchar_t *name18; // +0x18 own, 1 files; also: wchar_t* name18
                           // (structs.csv, 1 files)
};
