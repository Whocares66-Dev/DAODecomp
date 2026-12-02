#pragma once
#include "Fesl/FeslUnknown_00432220.h"
#include <stddef.h>

namespace Fesl
{
class FeslUnknown_00431350;
class FeslUnknown_00431B50;
class FeslUnknown_00433E60;

// The session the dispatcher keeps at +0x7C (FeslUnknown_00431AA0::session): 0x930 bytes, built by 0x00435070.
class FeslUnknown_00435070
{
  public:
    FeslUnknown_00435070(); // 0x00435070
    void FUN_00433A90();    // 0x00433A90, called when the dispatcher reports an error (0x00433B10)
    // 0x004326A0: frees the buffer at +0x92C and allocates `size` bytes for it (none when size <= 0).
    char *FUN_004326A0(int size);

    FeslUnknown_00431B50 *countries; // +0x000 (vftable 0x00AE5394)
    FeslUnknown_00433E60 *list04;    // +0x004, 8-byte string list (vftable 0x00AE5494)
    FeslUnknown_00433E60 *list08;    // +0x008, 8-byte string list (vftable 0x00AE5494)
    FeslUnknown_00431350 *account;   // +0x00C
    FeslUnknown_00432220 settings;   // +0x010 (FeslUnknown_00431810::FUN_00431850 returns its address)
    char text46C[0x400];             // +0x46C, the login text handler 15 passes to the listeners (0x00434B90)
    char name86C[0x40];              // +0x86C, the name handler 12 stores on login (0x00434950)
    char unk8AC[0x80];               // +0x8AC
    char *termsOfService;            // +0x92C, the terms text handler 10 reads (0x00434530), see FUN_004326A0
};

typedef char FeslUnknown_00435070_off_settings[offsetof(FeslUnknown_00435070, settings) == 0x10 ? 1 : -1];
typedef char FeslUnknown_00435070_size[sizeof(FeslUnknown_00435070) == 0x930 ? 1 : -1];

} // namespace Fesl
