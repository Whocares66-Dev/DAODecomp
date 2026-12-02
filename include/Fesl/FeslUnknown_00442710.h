#pragma once
// Provisional FESL container/manager class (no RTTI; allocated as 0x130 bytes
// by 0x00443550, constructed by 0x004430B0, non-deleting destructor 0x00443210;
// vftable 0x00AE59E8 of 21 slots, inherits FeslUnknown_00442550 at +0). Lowest
// known vftable method: 0x00442710.
#include <stddef.h>
#include "Fesl/FeslUnknown_00442A80.h"
#include "Fesl/FeslUnknown_00433210.h"
#include "Fesl/FeslUnknown_00442B40.h"
#include <Fesl/FeslUnknown_00442550.h>

namespace Fesl
{

class FeslUnknown_0041E270;
class FeslUnknown_0041F960;
class FeslUnknown_004424B0;
class FeslUnknown_0042F830;

class FeslUnknown_00442710 : public FeslUnknown_00442550
{
  public:
    FeslUnknown_00442710(FeslUnknown_0042F830 *hub); // 0x004430B0
    virtual ~FeslUnknown_00442710();                 // slot 0, 0x00443580 (scalar deleting; body
                                                     // 0x00443210)
    virtual FeslUnknown_0041E270 *vf04(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                       float unused); // slot 1, 0x00443B40
    virtual FeslUnknown_0041E270 *vf08(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                       __int64 unused); // slot 2, 0x00443B00
    virtual FeslUnknown_0041E270 *vf0C(FeslUnknown_004424B0 *value, __int64 id,
                                       const char *name); // slot 3, 0x00443AC0
    virtual void vf10(FeslUnknown_004424B0 *value,
                      FeslUnknown_0041E270 *entry);                                       // slot 4, 0x00443790
    virtual bool vf14(const FeslUnknown_004424B0 *key, const FeslUnknown_0041E270 *user); // slot 5, 0x004437E0
    virtual FeslUnknown_0041E270 *FUN_00442710(__int64 id);                               // slot 6, 0x00442710
    virtual FeslUnknown_0041E270 *FUN_00442770(const char *name);                         // slot 7, 0x00442770
    virtual FeslUnknown_0041E270 *FUN_00442810(const unsigned *key);                      // slot 8, 0x00442810
    virtual FeslUnknown_0041E270 *FUN_00442890(int value);                                // slot 9, 0x00442890
    virtual void *FUN_004431A0();                                                         // slot 10, 0x004431A0
    virtual char *FUN_004431F0();                                                         // slot 11, 0x004431F0
    virtual __int64 vf30();                                                               // slot 12, 0x00443200
    virtual void vf34(int a, int b, int c, int d);                                        // slot 13, 0x00443D00
    virtual void vf38(int a, int b, int c);                                               // slot 14, 0x004431B0
    virtual void vf3C(int a, int b, int c, int d);                                        // slot 15, 0x00443E60
    virtual void vf40(int a, int b, int c);                                               // slot 16, 0x004431D0
    virtual void vf44(int a, int b, int c);                                               // slot 17, 0x00443C70
    virtual void vf48(int a, int b, int c);                                               // slot 18, 0x0048D0A0
    virtual void FUN_00443350(const unsigned char **packets,
                              unsigned count); // slot 19, 0x00443350
    virtual void FUN_004435B0(FeslUnknown_004424B0 *key,
                              void *out); // slot 20, 0x004435B0

    void FUN_00442580(const char *source, unsigned __int64 id); // 0x00442580
    void FUN_004437C0(FeslUnknown_004424B0 *value, __int64 id,
                      const char *name); // 0x004437C0
    void FUN_004432C0(FeslUnknown_004424B0 *value,
                      FeslUnknown_0041E270 *entry); // 0x004432C0
    FeslUnknown_0041E270 *FUN_00443630(FeslUnknown_004424B0 *value, __int64 id,
                                       const char *name); // 0x00443630

    void FUN_004438B0(FeslUnknown_0041F960 *response, int unused); // 0x004438B0

    FeslUnknown_00442A80 entries;   // +0x04
    void *unk30;                    // +0x30
    char unk34[0x84];               // +0x34
    __int64 unkB8;                  // +0xB8
    FeslUnknown_00433210 listeners; // +0xC0
    FeslUnknown_00442B40 callbacks; // +0x100
};

typedef char Fesl__FeslUnknown_00442710_off_entries[offsetof(FeslUnknown_00442710, entries) == 0x04 ? 1 : -1];
typedef char Fesl__FeslUnknown_00442710_off_unk30[offsetof(FeslUnknown_00442710, unk30) == 0x30 ? 1 : -1];
typedef char Fesl__FeslUnknown_00442710_off_unk34[offsetof(FeslUnknown_00442710, unk34) == 0x34 ? 1 : -1];
typedef char FeslUnknown_00442710_listeners_offset[offsetof(FeslUnknown_00442710, listeners) == 0xC0 ? 1 : -1];
typedef char FeslUnknown_00442710_callbacks_offset[offsetof(FeslUnknown_00442710, callbacks) == 0x100 ? 1 : -1];
typedef char Fesl__FeslUnknown_00442710_size[sizeof(FeslUnknown_00442710) == 0x130 ? 1 : -1];

} // namespace Fesl
