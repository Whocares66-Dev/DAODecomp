#pragma once
// sizeof 0xE8 (the allocation 0x00693FD2 pushes 0xE8), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>

class Tutorial : public SmartData::SmartObject {
public:
    virtual ~Tutorial();  // override slot 4, 0x00693610
    // virtual ~Tutorial();  // override slot 2 of the table at +8, 0x00693580 (not declared: secondary table)
    // virtual ~Tutorial();  // override slot 1 of the table at +28, 0x00693560 (not declared: secondary table)
    // virtual ~Tutorial();  // override slot 0 of the table at +32, 0x00693570 (not declared: secondary table)
    Tutorial(void* title, void* text, void* codexResRef);  // 0x00693390

    char attr58[52];  // +0x58
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;  // +0x8C
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC0;  // +0xC0
    // ends at +0xE8: the allocation 0x00693FD2 pushes 0xE8 and the constructor 0x00693390 writes nothing past attrC0
};
typedef char Tutorial_off_attr58[offsetof(Tutorial, attr58) == 0x58 ? 1 : -1];
typedef char Tutorial_off_attr8c[offsetof(Tutorial, attr8c) == 0x8C ? 1 : -1];
typedef char Tutorial_off_attrC0[offsetof(Tutorial, attrC0) == 0xC0 ? 1 : -1];
typedef char Tutorial_size[sizeof(Tutorial) == 0xE8 ? 1 : -1];
