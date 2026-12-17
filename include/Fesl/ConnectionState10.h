#pragma once

#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/CountryActivation.h"
#include <stddef.h>

namespace Fesl
{
class TxnPacket;

// Handler 10 in 0x00432E20: 0x4CC bytes allocated at 0x00433026, constructor 0x00432A00, table 0x00AE5228.
class ConnectionState10 : public ConnectionStateHandler
{
  public:
    explicit ConnectionState10(StateMachine *owner); // 0x00432A00
    virtual void OnActivate(const void *value);      // 0x00435FE0
    virtual void OnDeactivate(unsigned nextKey);     // 0x00431DF0
    virtual void vf2C(bool value);                   // 0x00432A90
    virtual void vf4C();                             // 0x00435610
    virtual void vf50();                             // 0x00432B00

    void HandleNuGetTosResponse(TxnPacket *response, int unused); // 0x00434530
    void NuGetTos(const char *code);                              // 0x00435560

    CountryActivation record; // +0x10, assigned by OnActivate (0x00435FE0) from a type-4 argument
};
} // namespace Fesl
