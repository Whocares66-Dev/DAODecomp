#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>

class ChanterBoard : public SmartData::SmartObject {
public:
    virtual ~ChanterBoard();  // override slot 4, 0x006F3350
    // virtual ~ChanterBoard();  // override slot 2 of the table at +8, 0x006F32A0 (not declared: secondary table)
    // virtual ~ChanterBoard();  // override slot 1 of the table at +28, 0x006F32B0 (not declared: secondary table)
    // virtual ~ChanterBoard();  // override slot 0 of the table at +32, 0x006F32C0 (not declared: secondary table)
    void AddEntry(void* plotRef, int visibleFlag, int acceptedFlag, bool accepted);  // 0x006F3370
    ChanterBoard();  // 0x006F3070

    SmartData::Attribute<void*> field58;  // +0x58
    char pad_0068[0xC];  // +0x68 nothing proves a field here
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field74;  // +0x74
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldA8;  // +0xA8
};
typedef char ChanterBoard_off_field58[offsetof(ChanterBoard, field58) == 0x58 ? 1 : -1];
typedef char ChanterBoard_off_field74[offsetof(ChanterBoard, field74) == 0x74 ? 1 : -1];
typedef char ChanterBoard_off_fieldA8[offsetof(ChanterBoard, fieldA8) == 0xA8 ? 1 : -1];
