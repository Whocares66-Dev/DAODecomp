#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{
class FeslUnknown_0041F960;
class FeslUnknown_00431350;

// Handler 11 in 0x00432E20: 0x20 bytes allocated at 0x0043304D, vftable 0x00AE4E48 (scalar deleting destructor
// 0x00432B50, OnActivate 0x00436380, vf34 0x00436400).
class FeslUnknown_00432B50 : public FeslUnknown_0041D430
{
  public:
    // The OnActivate argument (type 5): unk04 goes to +0x14; when `send` is set the account request is sent at once.
    struct Activation
    {
        int type; // 5
        int unk04;
        bool send;     // +0x08
        bool unknown9; // +0x09, the request's flag (0x00436020)
    };

    virtual ~FeslUnknown_00432B50();            // 0x00432B50 (scalar deleting)
    virtual void OnActivate(int value);         // 0x00436380
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    virtual void vf34(int account, int flag); // 0x00436400: FUN_00436020
    virtual void vf4C();                      // 0x00432C10
    virtual void vf50(); // 0x00432B80: clears the pending text, or enters the error state, or state 7

    // 0x00436020: sends the account (copied into the session's account first) with callback 0x00435620.
    void FUN_00436020(const FeslUnknown_00431350 *account, bool flag);
    void FUN_00435620(FeslUnknown_0041F960 *response, int unused); // 0x00435620
    // 0x004346A0: collects the reply's field errors; returns the status to report (0x15 when nothing was reported).
    int FUN_004346A0(FeslUnknown_0041F960 *response);

    int unk10;
    int unk14;
    bool clearText;   // +0x18
    bool reportError; // +0x19
    bool flag1A;      // +0x1A, the flag argument of 0x00436020
    int error;        // +0x1C
};

typedef char FeslUnknown_00432B50_size[sizeof(FeslUnknown_00432B50) == 0x20 ? 1 : -1];

} // namespace Fesl
