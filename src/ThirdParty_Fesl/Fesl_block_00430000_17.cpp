// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/StateMachine.h"

struct FeslEvent
{
    int type;
    int createFlags;
    char send;
    char flag9;
};

// From src/ThirdParty_Fesl/0x004326A0_FUN_004326A0.cpp
// Frees the existing buffer and allocates a replacement for a positive size.
// FUNCTION: 0x004326A0
char *Fesl::ConnectionSession::AllocTermsOfService(int size)
{
    if (termsOfService)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(termsOfService, 0);
        termsOfService = 0;
    }
    if (size > 0)
        termsOfService = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 0));
    return termsOfService;
}

// From src/ThirdParty_Fesl/0x00432A90_FUN_00432A90.cpp
// Dispatches an event or invokes the virtual handler based on the argument and
// state.
// FUNCTION: 0x00432A90
void Fesl::ConnectionState10::vf2C(bool value)
{
    if (value)
    {
        if (record.mode == 1)
        {
            FeslEvent event;
            event.createFlags = 0;
            event.send = 0;
            event.flag9 = 0;
            event.type = 5;
            dispatcher->EnterState(11, reinterpret_cast<int>(&event));
        }
        else
        {
            dispatcher->EnterState(7, reinterpret_cast<int>(&record.data));
        }
    }
    else
    {
        vf50();
    }
}
