#pragma once

// The CPU feature singleton. Get (0x004D2610) builds a function-static instance at 0x00C2BF50 (guard 0x00C2BF54, so at
// most 4 bytes) and registers an exit stub that is a lone ret (0x00AD5810): an empty, inline, user-declared destructor.
// Detect (0x004D25E0) stores DetectSSE at +0 and DetectSSE2 at +1. The constructor is throw(): Get registers the exit
// stub with no unwind state around the construction.
class CpuFeatures {
public:
    CpuFeatures() throw();        // 0x004D2600
    ~CpuFeatures() {}
    void Detect();                // 0x004D25E0
    bool DetectSSE();             // 0x004D2480
    bool DetectSSE2();            // 0x004D2530
    static void* Get();           // 0x004D2610
    bool hasSSE;                  // +0
    bool hasSSE2;                 // +1
};
