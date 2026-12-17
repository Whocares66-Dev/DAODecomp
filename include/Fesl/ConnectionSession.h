#pragma once
#include "Fesl/FeslAlloc.h"
#include "Fesl/SessionSettings.h"
#include <stddef.h>

namespace Fesl
{
class AccountInfo;
class CountryTable;
class TextList;

// The session the dispatcher keeps at +0x7C (ConnectionStateMachine::session): 0x930 bytes, built by 0x00435070.
class ConnectionSession
{
  public:
    ConnectionSession(); // 0x00435070
    // Expanded in ConnectionStateMachine's destructor 0x00435250: Reset, then the owned objects.
    ~ConnectionSession();
    void Reset(); // 0x00433A90, called when the dispatcher reports an error (0x00433B10)
    // 0x004326A0: frees the buffer at +0x92C and allocates `size` bytes for it (none when size <= 0).
    char *AllocTermsOfService(int size);

    static void *operator new(size_t size)
    {
        return FUN_0041E210(size);
    }
    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    CountryTable *countries;  // +0x000 (vftable 0x00AE5394)
    TextList *list04;         // +0x004, 8-byte string list (vftable 0x00AE5494)
    TextList *list08;         // +0x008, 8-byte string list (vftable 0x00AE5494)
    AccountInfo *account;     // +0x00C
    SessionSettings settings; // +0x010 (ConnectionManagerImpl::FUN_00431850 returns its address)
    char text46C[0x400];      // +0x46C, the login text handler 15 passes to the listeners (0x00434B90)
    char name86C[0x40];       // +0x86C, the name handler 12 stores on login (0x00434950)
    char customText[0x80];    // +0x8AC
    char *termsOfService;     // +0x92C, the terms text handler 10 reads (0x00434530), see FUN_004326A0
};

} // namespace Fesl
