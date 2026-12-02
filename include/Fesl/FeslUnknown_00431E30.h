#pragma once

#include "Fesl/FeslUnknown_004311C0.h"
#include "Fesl/FeslUnknown_004311F0.h"
#include <stddef.h>

namespace Fesl
{
class FeslUnknown_0041F960;
// Handler 8 in 0x00432E20, allocated at 0x00432FAA, table 0x00AE51D0.
class FeslUnknown_00431E30 : public FeslUnknown_004311C0
{
  public:
    virtual ~FeslUnknown_00431E30();               // 0x00432890 (scalar deleting)
    virtual void OnActivate(int value);            // 0x00433420
    virtual void OnDeactivate(unsigned nextKey);   // 0x00455850
    virtual void vf0C();                           // 0x005BDCF0
    virtual void vf10();                           // 0x005BDCF0
    virtual void vf14();                           // 0x005BDCF0
    virtual void vf18();                           // 0x005BDCF0
    virtual void vf1C();                           // 0x005BDCF0
    virtual void vf20();                           // 0x005BDCF0
    virtual void vf24();                           // 0x005BDCF0
    virtual void vf28(int arg);                    // 0x00455850
    virtual void vf2C(int arg);                    // 0x00455850
    virtual void vf30();                           // 0x005BDCF0
    virtual void vf34(int a, int b);               // 0x00738C90
    virtual void vf38(int a, int b, int c, int d); // 0x0041D430
    virtual void vf3C(int value);                  // 0x00435480
    virtual void vf40(int value);                  // 0x00455850
    virtual void vf44(int value);                  // 0x00455850
    virtual void vf48(int value);                  // 0x00455850
    virtual void FUN_00433470();                   // 0x00433470
    virtual void FUN_00431E30();                   // 0x00431E30
    virtual void vf54();                           // 0x004322B0

    void FUN_00434480(FeslUnknown_0041F960 *response, int unused); // 0x00434480

    int unk0C;
    int type;
    FeslUnknown_004311F0 data;
};
typedef char ConnectionHandlerSize[sizeof(FeslUnknown_00431E30) == 0x4BC ? 1 : -1];
} // namespace Fesl
