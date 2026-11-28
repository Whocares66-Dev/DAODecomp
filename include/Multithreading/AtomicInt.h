#pragma once

namespace Multithreading
{
// A 4-byte integer changed with the Interlocked functions. Exchange 0x004EBB40
// is InterlockedExchange(&value, v). TaskGroup's constructor (0x004D7EA0)
// stores 0 into it before calling Exchange(-1).
class AtomicInt
{
  public:
    AtomicInt() : value(0)
    {
    }
    int PostDecrement(); // 0x004EBB50
    void Exchange(long v);
    long Get() const;    // 0x004621C0 (folded one-instruction getter, `mov eax,[ecx];
                         // ret`): TaskGroup::Wait reads +0x1C/+0x20 through it
    long volatile value; // +0
};
} // namespace Multithreading
