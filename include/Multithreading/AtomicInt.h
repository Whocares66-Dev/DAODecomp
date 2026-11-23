#pragma once

namespace Multithreading {
// A 4-byte integer changed with the Interlocked functions. Exchange 0x004EBB40 is InterlockedExchange(&value, v).
// TaskGroup's constructor (0x004D7EA0) stores 0 into it before calling Exchange(-1).
class AtomicInt {
public:
    AtomicInt() : value(0) {}
    void Exchange(long v);
    long volatile value;  // +0
};
}
