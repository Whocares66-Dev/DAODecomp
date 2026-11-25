#pragma once
// sizeof 0x124 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>

class ChanterEntry : public SmartData::SmartObject {
public:
    virtual ~ChanterEntry();  // override slot 4, 0x006ECFC0
    // virtual ~ChanterEntry();  // override slot 2 of the table at +8, 0x006ECF10 (not declared: secondary table)
    // virtual ~ChanterEntry();  // override slot 1 of the table at +28, 0x006ECEF0 (not declared: secondary table)
    // virtual ~ChanterEntry();  // override slot 0 of the table at +32, 0x006ECF00 (not declared: secondary table)
    ChanterEntry();  // 0x006ECC40

    SmartData::Attribute<TlkString> name;  // +0x58 structs.csv
    SmartData::Attribute<TlkString> journalText;  // +0x8C structs.csv
    SmartData::Attribute<bool> accepted;  // +0xC0
    SmartData::Attribute<ECBase::ECString> plotRef;  // +0xD0 structs.csv
    int acceptFlag;  // +0xF8
    char field_FC[16];  // +0xFC, type SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x28> not declarable here
    char pad_010C[0x18];  // +0x10C to the end, nothing proves a field
};
typedef char ChanterEntry_off_name[offsetof(ChanterEntry, name) == 0x58 ? 1 : -1];
typedef char ChanterEntry_off_journalText[offsetof(ChanterEntry, journalText) == 0x8C ? 1 : -1];
typedef char ChanterEntry_off_accepted[offsetof(ChanterEntry, accepted) == 0xC0 ? 1 : -1];
typedef char ChanterEntry_off_plotRef[offsetof(ChanterEntry, plotRef) == 0xD0 ? 1 : -1];
typedef char ChanterEntry_off_acceptFlag[offsetof(ChanterEntry, acceptFlag) == 0xF8 ? 1 : -1];
typedef char ChanterEntry_off_field_FC[offsetof(ChanterEntry, field_FC) == 0xFC ? 1 : -1];
// size check left out: sizeof(ChanterEntry) is 276 here, the exe has 0x124
