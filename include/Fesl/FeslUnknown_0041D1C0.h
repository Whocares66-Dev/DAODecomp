#pragma once

#include "Fesl/FeslUnknown_0041D1B0.h"
#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{

class FeslUnknown_0041F960;

// Tag field selector at 0x00AE1A28. Its complete 0x4C-byte footprint
// runs from +0x44 to +0x90 in the constructor at 0x00426370.
class FeslUnknown_0041D1C0 : public FeslUnknown_0041D1B0
{
  public:
    // Stores in this order in both inlined copies (0x00422100, 0x00426370).
    __forceinline FeslUnknown_0041D1C0()
    {
        suffix[0] = 0;
        prefix[0] = 0;
        owner = 0;
        count = 0;
    }

    virtual ~FeslUnknown_0041D1C0(); // scalar deleting 0x004224B0
    virtual int vf04(void *output);  // 0x0041CF20
    virtual int vf08(void *input);   // 0x0041D080
    virtual bool vf0C() const;
    virtual unsigned GetCount() const;
    virtual unsigned vf14() const;
    virtual unsigned FUN_0041D1C0() const; // 0x0041D1C0
    virtual unsigned vf1C() const;
    virtual void FUN_00425DA0(const char *key, unsigned char *out,
                              int size);                          // 0x00425DA0
    virtual int FUN_0041D1D0(const char *key, const char *value); // 0x0041D1D0
    virtual void FUN_00425DC0(const char *key, char fallback);    // 0x00425DC0
    virtual int vf2C(const char *key, char value);
    virtual int FUN_00425DE0(const char *key, int fallback); // 0x00425DE0
    virtual int vf34(const char *key, int value);
    virtual __int64 vf38(const char *key, __int64 fallback);     // 0x0042B920
    virtual int FUN_0041D1E0(int first, int second, int third);  // 0x0041D1E0
    virtual float FUN_00425E50(const char *key, float fallback); // 0x00425E50
    virtual int vf44(int first, int second, int third);
    virtual char *FUN_0041D2B0() const; // 0x0041D2B0
    virtual bool FUN_0041D2C0(unsigned char **input, char *output,
                              unsigned size); // 0x0041D2C0
    virtual int FUN_0041D1F0(int value);      // 0x0041D1F0
    virtual void vf54(int first, int second, int third, int fourth);
    virtual void vf58(FeslUnknown_0041F960 *fields, const char *prefix,
                      const char *suffix); // no-op here (0x0048D0A0); derived selectors write their attributes

    void FUN_0041D200(FeslUnknown_0041F960 *fields, const char *prefix,
                      const char *suffix); // 0x0041D200
    bool FUN_00422500(const char *key, unsigned char *out, int size,
                      bool raw);                                 // 0x00422500
    bool FUN_004225A0(const char *key, char fallback, char raw); // 0x004225A0

    // The scalar deleting destructor (0x004224B0) frees through the FESL allocator.
    static __forceinline void operator delete(void *memory)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(memory, 0);
        else
            free(memory);
    }

  private:
    unsigned count;
    char suffix[32];
    char prefix[32];
    FeslUnknown_0041F960 *owner;
};

typedef char FeslUnknown_0041D1C0_size[sizeof(FeslUnknown_0041D1C0) == 0x4C ? 1 : -1];

} // namespace Fesl
