#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "Gff4/StructReader.h"
#include "TlkString.h"
#include <string>
#include <utility>
#include <stddef.h>
class LocString;
class HeroInfo : public SmartData::SmartObject
{
  public:
    HeroInfo(std::pair<ECBase::ECString, std::pair<unsigned int, int> > info); // 0x006CCF30
    // The same constructor as SaveLoadProxy::AddHero 0x006CEA00 calls it: the
    // time's two dwords pushed, then the name copied below them (the same
    // stack layout as the pair above).
    HeroInfo(ECBase::ECString name, unsigned __int64 time); // 0x006CCF30
    virtual ~HeroInfo();                                    // 0x006CBC20 (deleting destructor in slot 4 at
                                                            // 0x006CD590)
    // virtual ~HeroInfo();  // override slot 2 of the table at +8, 0x006CBD50
    // (not declared: secondary table) virtual ~HeroInfo();  // override slot 1 of
    // the table at +28, 0x006CBD60 (not declared: secondary table) virtual
    // ~HeroInfo();  // override slot 0 of the table at +32, 0x006CBD40 (not
    // declared: secondary table)
    void ReadMetaBackground(Gff4::StructReader reader,
                            LocString *dest);                        // 0x006CC6A0
    void ReadMetaGender(Gff4::StructReader reader, LocString *dest); // 0x006CC570
    void ReadMetaName(Gff4::StructReader reader,
                      ECBase::ECString *dest);                     // 0x006CC090
    void ReadMetaRace(Gff4::StructReader reader, LocString *dest); // 0x006CC440

    unsigned int unk58; // +0x58
    int unk5C;          // +0x5C
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m60; // +0x60
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m70;              // +0x70
    ECBase::ECString m98; // +0x98
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        mB4; // +0xB4
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        mE8; // +0xE8
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        mF8; // +0xF8
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m12C; // +0x12C
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m160; // +0x160
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m194; // +0x194
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m1BC; // +0x1BC
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m1E4; // +0x1E4
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m20C;         // +0x20C
    char pad_0234[4]; // nothing in the constructor 0x006CCF30 writes it; the
                      // allocation 0x006CEA2D pushes 0x238
};
typedef char HeroInfo_size[sizeof(HeroInfo) == 0x238 ? 1 : -1];
typedef char HeroInfo_off_m60[offsetof(HeroInfo, m60) == 0x60 ? 1 : -1];
typedef char HeroInfo_off_m70[offsetof(HeroInfo, m70) == 0x70 ? 1 : -1];
typedef char HeroInfo_off_m98[offsetof(HeroInfo, m98) == 0x98 ? 1 : -1];
typedef char HeroInfo_off_mB4[offsetof(HeroInfo, mB4) == 0xB4 ? 1 : -1];
typedef char HeroInfo_off_mE8[offsetof(HeroInfo, mE8) == 0xE8 ? 1 : -1];
typedef char HeroInfo_off_mF8[offsetof(HeroInfo, mF8) == 0xF8 ? 1 : -1];
typedef char HeroInfo_off_m12C[offsetof(HeroInfo, m12C) == 0x12C ? 1 : -1];
typedef char HeroInfo_off_m160[offsetof(HeroInfo, m160) == 0x160 ? 1 : -1];
typedef char HeroInfo_off_m194[offsetof(HeroInfo, m194) == 0x194 ? 1 : -1];
typedef char HeroInfo_off_m1BC[offsetof(HeroInfo, m1BC) == 0x1BC ? 1 : -1];
typedef char HeroInfo_off_m1E4[offsetof(HeroInfo, m1E4) == 0x1E4 ? 1 : -1];
typedef char HeroInfo_off_m20C[offsetof(HeroInfo, m20C) == 0x20C ? 1 : -1];
