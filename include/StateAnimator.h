#pragma once
// The animator a CCAreaOfEffectObject keeps for its state animations (+0x490). Polymorphic: its first virtual slot is
// the scalar deleting destructor, which the area of effect's cleanup 0x007E4663 calls with 1 (a delete). Nothing in
// the area of effect's own code creates one.
class StateAnimator
{
  public:
    virtual ~StateAnimator();
};
