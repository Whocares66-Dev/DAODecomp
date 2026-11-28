#pragma once
// sizeof 0x174 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <stddef.h>
struct _SYSTEMTIME;
typedef _SYSTEMTIME SYSTEMTIME;

class Offer
{
  public:
    void MarkStaleIfOlderThanADay(); // 0x00498830
    Offer();                         // 0x00497360
    Offer(const Offer &other);       // 0x00497B90
    Offer(const ECBase::ECString &p1, const ECBase::ECString &p2, const ECBase::ECString &p3, ECBase::ECString *p4,
          const ECBase::ECString &p5, const ECBase::ECString &p6, const ECBase::ECString &p7,
          const ECBase::ECString &p8, const ECBase::ECString &p9, const ECBase::ECString &p10,
          const ECBase::ECString &p11, const ECBase::ECString &p12, const ECBase::ECString &p13,
          const ECBase::ECString &p14, unsigned char p15, unsigned char p16, unsigned char p17); // 0x00498C10
    bool ParseDate(SYSTEMTIME *systemTime);                                                      // 0x00498130
    Offer &operator=(const Offer &other);                                                        // 0x00497DD0
    ~Offer();                                                                                    // 0x00497460

    ECBase::ECString unk00;  // +0x0
    ECBase::ECString unk1C;  // +0x1C
    ECBase::ECString unk38;  // +0x38
    int unk54;               // +0x54
    ECBase::ECString unk58;  // +0x58
    ECBase::ECString unk74;  // +0x74
    ECBase::ECString unk90;  // +0x90
    ECBase::ECString unkAC;  // +0xAC
    ECBase::ECString unkC8;  // +0xC8
    ECBase::ECString unkE4;  // +0xE4
    ECBase::ECString unk100; // +0x100
    ECBase::ECString unk11C; // +0x11C
    ECBase::ECString unk138; // +0x138
    ECBase::ECString unk154; // +0x154
    unsigned char unk170;    // +0x170
    unsigned char unk171;    // +0x171
    unsigned char unk172;    // +0x172
    unsigned char unk173;    // +0x173
};
typedef char Offer_off_unk00[offsetof(Offer, unk00) == 0x0 ? 1 : -1];
typedef char Offer_off_unk1C[offsetof(Offer, unk1C) == 0x1C ? 1 : -1];
typedef char Offer_off_unk38[offsetof(Offer, unk38) == 0x38 ? 1 : -1];
typedef char Offer_off_unk54[offsetof(Offer, unk54) == 0x54 ? 1 : -1];
typedef char Offer_off_unk58[offsetof(Offer, unk58) == 0x58 ? 1 : -1];
typedef char Offer_off_unk74[offsetof(Offer, unk74) == 0x74 ? 1 : -1];
typedef char Offer_off_unk90[offsetof(Offer, unk90) == 0x90 ? 1 : -1];
typedef char Offer_off_unkAC[offsetof(Offer, unkAC) == 0xAC ? 1 : -1];
typedef char Offer_off_unkC8[offsetof(Offer, unkC8) == 0xC8 ? 1 : -1];
typedef char Offer_off_unkE4[offsetof(Offer, unkE4) == 0xE4 ? 1 : -1];
typedef char Offer_off_unk100[offsetof(Offer, unk100) == 0x100 ? 1 : -1];
typedef char Offer_off_unk11C[offsetof(Offer, unk11C) == 0x11C ? 1 : -1];
typedef char Offer_off_unk138[offsetof(Offer, unk138) == 0x138 ? 1 : -1];
typedef char Offer_off_unk154[offsetof(Offer, unk154) == 0x154 ? 1 : -1];
typedef char Offer_off_unk170[offsetof(Offer, unk170) == 0x170 ? 1 : -1];
typedef char Offer_off_unk171[offsetof(Offer, unk171) == 0x171 ? 1 : -1];
typedef char Offer_off_unk172[offsetof(Offer, unk172) == 0x172 ? 1 : -1];
typedef char Offer_off_unk173[offsetof(Offer, unk173) == 0x173 ? 1 : -1];
typedef char Offer_size[sizeof(Offer) == 0x174 ? 1 : -1];
