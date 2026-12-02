#pragma once
#include "Fesl/FeslUnknown_0041D430.h"
#include "Fesl/FeslUnknown_004311F0.h"

namespace Fesl
{
class FeslUnknown_0041F960;

// Handler 7 in 0x00432E20: 0x4C0 bytes allocated at 0x00432F5A, vftable 0x00AE5178 (scalar deleting
// destructor 0x00432860, OnActivate 0x00435DE0, vf38 0x00435EA0, vf4C 0x00433400).
class FeslUnknown_00431D60 : public FeslUnknown_0041D430
{
  public:
    virtual void vf10(); // 0x00431D60: enters state 9

    // 0x00435360: sends the login (by info, else by nuid and password) unless one is pending, keeps the request
    // id in unk4B8 and the credentials in `data`; the reply goes to 0x004341F0.
    void FUN_00435360(const char *nuid, const char *password, const char *info, char encrypted, const char *tos);
    void FUN_004341F0(FeslUnknown_0041F960 *response, int unused); // 0x004341F0

    FeslUnknown_004311F0 data; // +0x10
    int unk4B8;                // +0x4B8, cleared by 0x00435DE0
    int unk4BC;
};

typedef char FeslUnknown_00431D60_size[sizeof(FeslUnknown_00431D60) == 0x4C0 ? 1 : -1];

} // namespace Fesl
