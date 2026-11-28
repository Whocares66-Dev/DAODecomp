#pragma once
// Drafted by tools/gen_headers.py for NXU_userNotify: verify and fix; every
// line is from what matched files prove. sizeof 0x4 (structs.csv / matched
// files), 51 virtual slots own, 0 overrides.
#include <stddef.h>

class NXU_userNotify
{
  public:
    virtual ~NXU_userNotify();      // new slot 0, 0x00821580
    virtual void vf04();            // new slot 1, 0x0048D0A0
    virtual void vf08();            // new slot 2, 0x00455850
    virtual void vf0C();            // new slot 3, 0x00738C90
    virtual void vf10();            // new slot 4, 0x00738C90
    virtual void vf14();            // new slot 5, 0x00738C90
    virtual void NXU_notifyActor(); // new slot 6, 0x00738C90
    virtual void vf1C();            // new slot 7, 0x00738C90
    virtual void vf20();            // new slot 8, 0x00738C90
    virtual void vf24();            // new slot 9, 0x00738C90
    virtual void NXU_notifyTriangleMesh(void *triangleMesh,
                                        void *unused); // new slot 10, 0x00738C90
    virtual void vf2C();                               // new slot 11, 0x00738C90
    virtual void vf30();                               // new slot 12, 0x00738C90
    virtual void vf34();                               // new slot 13, 0x00738C90
    virtual void vf38();                               // new slot 14, 0x00738C90
    virtual void vf3C();                               // new slot 15, 0x00738C90
    virtual void vf40();                               // new slot 16, 0x00738C90
    virtual void vf44();                               // new slot 17, 0x00738C90
    virtual void vf48();                               // new slot 18, 0x006D27E0
    virtual void vf4C();                               // new slot 19, 0x00722AE0
    virtual void vf50();                               // new slot 20, 0x00821560
    virtual void vf54();                               // new slot 21, 0x00821560
    virtual void vf58();                               // new slot 22, 0x00821560
    virtual void vf5C();                               // new slot 23, 0x00821560
    virtual void vf60();                               // new slot 24, 0x00A1C470
    virtual void vf64();                               // new slot 25, 0x00A1C470
    virtual void vf68();                               // new slot 26, 0x00A1C470
    virtual void vf6C();                               // new slot 27, 0x00821560
    virtual void vf70();                               // new slot 28, 0x00821560
    virtual void vf74();                               // new slot 29, 0x00821560
    virtual void vf78();                               // new slot 30, 0x00821560
    virtual void vf7C();                               // new slot 31, 0x00821560
    virtual void vf80();                               // new slot 32, 0x00821560
    virtual void vf84();                               // new slot 33, 0x00821560
    virtual void vf88();                               // new slot 34, 0x00821570
    virtual void vf8C();                               // new slot 35, 0x0048D0A0
    virtual void vf90();                               // new slot 36, 0x00455850
    virtual void vf94();                               // new slot 37, 0x00738C90
    virtual void vf98();                               // new slot 38, 0x00738C90
    virtual void vf9C();                               // new slot 39, 0x00738C90
    virtual void vfA0();                               // new slot 40, 0x00738C90
    virtual void vfA4();                               // new slot 41, 0x00738C90
    virtual void vfA8();                               // new slot 42, 0x00738C90
    virtual void vfAC();                               // new slot 43, 0x00738C90
    virtual void vfB0();                               // new slot 44, 0x00738C90
    virtual void vfB4();                               // new slot 45, 0x00738C90
    virtual void vfB8();                               // new slot 46, 0x00738C90
    virtual void vfBC();                               // new slot 47, 0x00738C90
    virtual void vfC0();                               // new slot 48, 0x00738C90
    virtual void vfC4();                               // new slot 49, 0x00738C90
    virtual void vfC8();                               // new slot 50, 0x00738C90
};
typedef char NXU_userNotify_size[sizeof(NXU_userNotify) == 0x4 ? 1 : -1];
