#pragma once

#include "Fesl/StateHandler.h"

namespace Fesl
{
class AccountInfo;
class ConnectionStateMachine;
class NameRequest;
class TxnPacket;

// The abstract handler between StateHandler and the handlers registered in 0x00432E20. Its own
// vftable is not in the executable (never instantiated); every handler table (0x00AE4C38..0x00AE5280) repeats
// its 22 slots with the no-op defaults below folded to 0x005BDCF0 (ret), 0x00455850 (ret 4),
// 0x00738C90 (ret 8) and 0x0041D430 (ret 0x10). The dispatcher calls slot 8 on its active handler
// in 0x00433C50.
class ConnectionStateHandler : public StateHandler
{
  public:
    explicit __forceinline ConnectionStateHandler(StateMachine *owner) : StateHandler(owner), stateFlags(0)
    {
    }
    ConnectionStateMachine *GetConnectionStateMachine() const;
    virtual void vf0C()
    {
    }
    virtual void vf10()
    {
    }
    virtual void vf14()
    {
    }
    virtual void vf18()
    {
    }
    virtual void vf1C()
    {
    }
    virtual void vf20()
    {
    }
    virtual void vf24()
    {
    }
    virtual void vf28(const char *countryCode)
    {
    }
    virtual void vf2C(bool)
    {
    }
    virtual void vf30()
    {
    }
    virtual void vf34(const AccountInfo *, int)
    {
    }
    // Login: by nuid and password, or by the login info (0x00432590 / 0x004325C0).
    virtual void vf38(const char *nuid, const char *password, const char *info, char encrypted)
    {
    }
    virtual void vf3C(const char *)
    {
    }
    virtual void vf40(const char *)
    {
    }
    virtual void vf44(const NameRequest *)
    {
    }
    virtual void vf48(char *)
    {
    }
    virtual void vf4C()
    {
    }
    virtual void vf50(); // 0x004322B0 (forwards to the dispatcher)
    virtual void vf54(); // 0x004322B0

    // 0x00433F20: on statuses 0/1 of the session settings (and no +0x12A), enters state 16 with the status (1)
    // or reports error -220; false otherwise. Handler 12 (0x00434950) and the login callback 0x004341F0 call it.
    bool FUN_00433F20(int status);
    int CompleteLogin(TxnPacket *input); // 0x00433F90

    int stateFlags; // zeroed by every allocation in 0x00432E20
};
} // namespace Fesl
