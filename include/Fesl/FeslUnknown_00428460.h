#pragma once
// Provisional FESL Account ("acct") service class (no RTTI; constructed by 0x0042B8B0 with
// size 0xC: primary vftable 0x00AE41E8 at +0 with 37 slots, secondary base at +4 with
// vftable + int unk8 at +8; scalar deleting destructor 0x0042B840 at slot 2).
#include <stddef.h>

namespace Fesl {

class FeslUnknown_00428460 {
public:
    virtual int vf00();                                                                         // slot 0, 0x00428460
    virtual void* vf04(void* owner);                                                            // slot 1, 0x0042A3F0
    virtual ~FeslUnknown_00428460();                                                            // slot 2, 0x0042B840 (scalar deleting)
    virtual void vf0C(void* txn, const char* password, const char* newPassword, char encrypted);// slot 3, 0x0042A3A0 -> slot 31
    virtual void vf10();                                                                        // slot 4, 0x0042A3B0
    virtual int vf14(int a);                                                                    // slot 5, 0x0042A3C0 -> slot 34
    virtual void vf18();                                                                        // slot 6, 0x0042AAB0
    virtual void vf1C();                                                                        // slot 7, 0x0042A7C0
    virtual void vf20();                                                                        // slot 8, 0x0042A810
    virtual void vf24();                                                                        // slot 9, 0x0042B560
    virtual int vf28(int a);                                                                    // slot 10, 0x0042A3D0 -> slot 35
    virtual void vf2C();                                                                        // slot 11, 0x0042B360
    virtual void vf30();                                                                        // slot 12, 0x0042B1B0
    virtual void vf34();                                                                        // slot 13, 0x0042B330
    virtual void vf38();                                                                        // slot 14, 0x0042ACA0
    virtual void vf3C();                                                                        // slot 15, 0x0042E8D0
    virtual void vf40();                                                                        // slot 16, 0x0042E950
    virtual void vf44();                                                                        // slot 17, 0x0042B2D0
    virtual void vf48();                                                                        // slot 18, 0x0042A4A0
    virtual void vf4C();                                                                        // slot 19, 0x0042A9F0
    virtual void vf50();                                                                        // slot 20, 0x0042A550
    virtual void vf54();                                                                        // slot 21, 0x0042A710
    virtual void vf58();                                                                        // slot 22, 0x0042A750
    virtual void vf5C();                                                                        // slot 23, 0x0042A790
    virtual void vf60();                                                                        // slot 24, 0x0042A8D0
    virtual void vf64(int arg);                                                                 // slot 25, 0x0042A380
    virtual void vf68();                                                                        // slot 26, 0x0042ACD0
    virtual void vf6C();                                                                        // slot 27, 0x0042AD40
    virtual void vf70();                                                                        // slot 28, 0x0042AF00
    virtual void vf74();                                                                        // slot 29, 0x0042AF80
    virtual void vf78();                                                                        // slot 30, 0x0042B160
    virtual void vf7C(void* txn, const char* password, const char* newPassword, char encrypted);// slot 31, 0x0042A980
    virtual void vf80();                                                                        // slot 32, 0x0042AA30
    virtual void vf84();                                                                        // slot 33, 0x0042AA60
    virtual int vf88(int a);                                                                    // slot 34, 0x0042AAF0
    virtual int vf8C(int a);                                                                    // slot 35, 0x0042B390
    virtual void vf90();                                                                        // slot 36, 0x0042B230

    void* secondaryVptr;        // +0x04
    int unk08;                  // +0x08
};

typedef char Fesl__FeslUnknown_00428460_size[sizeof(FeslUnknown_00428460) == 0xC ? 1 : -1];

}
