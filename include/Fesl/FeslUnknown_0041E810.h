#pragma once
// Provisional classes for the FESL global critical-section / clock singleton at
// 0x00BF1DD4 (no RTTI):
//   Base FeslUnknown_0041E810, vftable 0x00AE1C90 (6 slots):
//     slot 0: 0x00423D00 (scalar deleting destructor; calls
//     DirtySDK::NetCritKill(crit) and clears crit) slot 1: _purecall slot 2:
//     _purecall slot 3: 0x0041E810 (DirtySDK::NetCritEnter) slot 4: 0x0041E820
//     (DirtySDK::NetCritTry) slot 5: 0x0041E840 (DirtySDK::NetCritLeave)
//   Derived singleton FeslUnknown_0041E860, vftable 0x00AE1CBC (installed on
//   0x00BF1DD4 in 0x00ACE470):
//     slot 1: 0x0041E860 (Sleep import thunk)
//     slot 2: 0x0041E870 (GetTickCount import thunk)
//   Getter: 0x0041E850 (returns &DAT_00bf1dd4)
// Size 8 bytes (vptr + DirtySDK::NetCrit* crit).
#include <stddef.h>

namespace DirtySDK
{
struct NetCrit;
}

namespace Fesl
{

class FeslUnknown_0041E810
{
  public:
    virtual ~FeslUnknown_0041E810();          // slot 0, 0x00423D00 (scalar deleting
                                              // destructor)
    virtual void Sleep(unsigned long ms) = 0; // slot 1, _purecall
    virtual unsigned long GetTickCount() = 0; // slot 2, _purecall
    virtual void Enter();                     // slot 3, 0x0041E810
    virtual bool TryEnter();                  // slot 4, 0x0041E820
    virtual void Leave();                     // slot 5, 0x0041E840

    DirtySDK::NetCrit *crit; // +0x04
};

class FeslUnknown_0041E860 : public FeslUnknown_0041E810
{
  public:
    virtual void Sleep(unsigned long ms); // slot 1, 0x0041E860
    virtual unsigned long GetTickCount(); // slot 2, 0x0041E870
};

typedef char Fesl__FeslUnknown_0041E810_size[sizeof(FeslUnknown_0041E810) == 8 ? 1 : -1];
typedef char Fesl__FeslUnknown_0041E860_size[sizeof(FeslUnknown_0041E860) == 8 ? 1 : -1];

} // namespace Fesl
