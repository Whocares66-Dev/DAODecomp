#pragma once
// Fesl::Debug: the FESL debug logger singleton (pointer at 0x00C1D9E8).
// Init (0x00427580) allocates 0x40 bytes through Fesl::Allocator (0x00C1D9E0, slot 7) and constructs it with
// 0x00422BF0, storing vftable 0x00AE2F5C (12 slots, no RTTI) at +0, two callbacks at +4 and +8, a dword at +0xC,
// a 0x400-byte buffer at +0x10 (size at +0x14), a DirtySDK::NetCrit ("PlasmaLoggingCrit", 0x24 bytes) at +0x18,
// and an enabled flag byte at +0x3C (set to 1 in ctor 0x00422BF0 and slot 2 0x00422C70, cleared in slot 3 0x00422C80).
// GetInstance (0x0041DF60) returns the pointer at 0x00C1D9E8.
#include <stddef.h>
#include "Fesl/FeslUnknown_0041CAD0.h"

namespace Fesl {

class Debug : public FeslUnknown_0041CAD0 {
public:
    Debug();                                                            // 0x00422BF0

    virtual void SetOutputCallback(int unk, void (__cdecl* callback)(int, const char*)); // slot 0, 0x0041DD90 (ret 8)
    virtual void SetFlushCallback(void (*callback)());                  // slot 1, 0x0041CD70 (ret 4)
    virtual void Enable();                                              // slot 2, 0x00422C70 (sets +0x3C = 1)
    virtual void Disable();                                             // slot 3, 0x00422C80 (sets +0x3C = 0)
    virtual void Write(const char* text);                               // slot 4, 0x0041DDB0 (ret 4)
    virtual void __cdecl Printf(unsigned size, const char* fmt, ...);       // slot 5, 0x0041DEA0 (variadic)
    virtual void vf18(int a, int b, int c);                             // slot 6, 0x00427630 (ret 0xC)
    virtual void vf1C(int a, int b, int c);                             // slot 7, 0x00427710 (ret 0xC)
    virtual int vf20(int error, const char* source, const char* file, long line);                      // slot 8, 0x0041DF00 (ret 0x10)
    // slot 9, ICF-folded at 0x00417250 (cmp dword ptr [ecx+4], 0; setne al; ret)
    virtual bool HasOutputCallback() const;
    virtual bool vf28();                                                // slot 10, 0x0041DE50
    virtual ~Debug() throw();                                                   // slot 11, 0x004275E0 (scalar deleting; body 0x00422C90)

    void FUN_0041DDF0(unsigned size);                                   // 0x0041DDF0

    static void Init();                                                 // 0x00427580
    static void operator delete(void* p);
    static Debug* GetInstance();                                        // 0x0041DF60

    void (__cdecl* outputCallback)(int, const char*);                                           // +0x04
    void (*flushCallback)();                                            // +0x08
    int unk0C;                                                          // +0x0C
    char* buffer;                                                       // +0x10
    unsigned int bufferSize;                                            // +0x14
    char crit[0x24];                                                    // +0x18 (DirtySDK::NetCrit "PlasmaLoggingCrit")
    bool enabled;                                                       // +0x3C
    char pad3D[3];                                                      // +0x3D
};

typedef char Fesl__Debug_off_buffer[offsetof(Debug, buffer) == 0x10 ? 1 : -1];
typedef char Fesl__Debug_off_crit[offsetof(Debug, crit) == 0x18 ? 1 : -1];
typedef char Fesl__Debug_off_enabled[offsetof(Debug, enabled) == 0x3C ? 1 : -1];
typedef char Fesl__Debug_size[sizeof(Debug) == 0x40 ? 1 : -1];

}
