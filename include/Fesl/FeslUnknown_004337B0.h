#pragma once

#include "Fesl/FeslUnknown_004311C0.h"
#include <stddef.h>

namespace Fesl
{
class FeslUnknown_0041F960;
class FeslUnknown_00431710;

// Handler 12 in 0x00432E20, allocated (0x60 bytes) at 0x0043308A, table 0x00AE4EA0.
// The scalar deleting destructor releases the record at +0x10.
class FeslUnknown_004337B0 : public FeslUnknown_004311C0
{
  public:
    virtual ~FeslUnknown_004337B0();                               // 0x004337B0 (scalar deleting)
    virtual void OnActivate(int value);                            // 0x00436840
    virtual void OnDeactivate(unsigned nextKey);                   // 0x00433D40
    virtual void vf0C();                                           // 0x005BDCF0
    virtual void vf10();                                           // 0x005BDCF0
    virtual void vf14();                                           // 0x005BDCF0
    virtual void vf18();                                           // 0x005BDCF0
    virtual void vf1C();                                           // 0x005BDCF0
    virtual void vf20();                                           // 0x005BDCF0
    virtual void vf24();                                           // 0x005BDCF0
    virtual void vf28(int arg);                                    // 0x00455850
    virtual void vf2C(int arg);                                    // 0x00455850
    virtual void vf30();                                           // 0x005BDCF0
    virtual void vf34(int a, int b);                               // 0x00738C90
    virtual void vf38(int a, int b, int c, int d);                 // 0x0041D430
    virtual void vf3C(int value);                                  // 0x00455850
    virtual void FUN_00436150(const char *name);                   // 0x00436150
    virtual void FUN_00436140(const FeslUnknown_00431710 *source); // 0x00436140
    virtual void FUN_004358F0(int value);                          // 0x004358F0
    virtual void FUN_00432C50();                                   // 0x00432C50
    virtual void FUN_00431E30();                                   // 0x00431E30
    virtual void vf54();                                           // 0x004322B0

    void FUN_00434880(FeslUnknown_0041F960 *response, int unused); // 0x00434880
    void FUN_00434950(FeslUnknown_0041F960 *response, int unused); // 0x00434950
    void FUN_00434A70(FeslUnknown_0041F960 *response, int unused); // 0x00434A70
    void FUN_00435730(const FeslUnknown_00431710 *source);         // 0x00435730
    void FUN_00435840(const char *name);                           // 0x00435840

    int unk0C;
    FeslUnknown_00431710 *record; // +0x10
    int nameTransaction;          // +0x14, set by 0x00435840
    int recordTransaction;        // +0x18, set by 0x00435730
    int valueTransaction;         // +0x1C, set by 0x004358F0
    char name[64];                // +0x20
};

typedef char FeslUnknown_004337B0_off_name[offsetof(FeslUnknown_004337B0, name) == 0x20 ? 1 : -1];
typedef char FeslUnknown_004337B0_size[sizeof(FeslUnknown_004337B0) == 0x60 ? 1 : -1];
} // namespace Fesl
