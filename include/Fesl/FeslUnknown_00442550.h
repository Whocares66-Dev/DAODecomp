#pragma once
// Provisional abstract FESL interface with vftable 0x00AE5960 (no RTTI): slot 0
// is its scalar deleting destructor 0x00442550, slots 1..19 are _purecall.
// The destructor of FeslUnknown_00442710 (0x00443210) installs it before the
// base's 0x00AE1944.
#include <Fesl/FeslUnknown_0041CC30.h>

namespace Fesl
{

class FeslUnknown_0041E270;
class FeslUnknown_004424B0;

class FeslUnknown_00442550 : public FeslUnknown_0041CC30
{
  public:
    virtual ~FeslUnknown_00442550()
    {
    } // slot 0, 0x00442550 (scalar deleting)
    virtual FeslUnknown_0041E270 *vf04(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                       float unused) = 0; // slot 1
    virtual FeslUnknown_0041E270 *vf08(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                       __int64 unused) = 0;                                            // slot 2
    virtual FeslUnknown_0041E270 *vf0C(FeslUnknown_004424B0 *value, __int64 id, const char *name) = 0; // slot 3
    virtual void vf10(FeslUnknown_004424B0 *value, FeslUnknown_0041E270 *entry) = 0;                   // slot 4
    virtual bool vf14(const FeslUnknown_004424B0 *key, const FeslUnknown_0041E270 *user) = 0;          // slot 5
    virtual FeslUnknown_0041E270 *FUN_00442710(__int64 id) = 0;                                        // slot 6
    virtual FeslUnknown_0041E270 *FUN_00442770(const char *name) = 0;                                  // slot 7
    virtual FeslUnknown_0041E270 *FUN_00442810(const unsigned *key) = 0;                               // slot 8
    virtual FeslUnknown_0041E270 *FUN_00442890(int value) = 0;                                         // slot 9
    virtual void *FUN_004431A0() = 0;                                                                  // slot 10
    virtual char *FUN_004431F0() = 0;                                                                  // slot 11
    virtual __int64 vf30() = 0;                                                                        // slot 12
    virtual void vf34(int a, int b, int c, int d) = 0;                                                 // slot 13
    virtual void vf38(int a, int b, int c) = 0;                                                        // slot 14
    virtual void vf3C(int a, int b, int c, int d) = 0;                                                 // slot 15
    virtual void vf40(int a, int b, int c) = 0;                                                        // slot 16
    virtual void vf44(int a, int b, int c) = 0;                                                        // slot 17
    virtual void vf48(int a, int b, int c) = 0;                                                        // slot 18
    virtual void FUN_00443350(const unsigned char **packets, unsigned count) = 0;                      // slot 19
};

typedef char Fesl__FeslUnknown_00442550_size[sizeof(FeslUnknown_00442550) == 4 ? 1 : -1];

} // namespace Fesl
