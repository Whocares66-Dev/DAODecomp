#pragma once
// sizeof 0x74 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include "ConversationLine.h"
class ConversationLine;

class ConversationRecord : public SmartData::SmartObject
{
  public:
    virtual ~ConversationRecord(); // override slot 4, 0x006F4B40
    // virtual ~ConversationRecord();  // override slot 2 of the table at +8,
    // 0x006F3630 (not declared: secondary table) virtual ~ConversationRecord();
    // // override slot 1 of the table at +28, 0x006F3640 (not declared: secondary
    // table) virtual ~ConversationRecord();  // override slot 0 of the table at
    // +32, 0x006F3620 (not declared: secondary table)
    ConversationRecord(); // 0x006F3530

    SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr; // +0x58
};
typedef char ConversationRecord_off_attr[offsetof(ConversationRecord, attr) == 0x58 ? 1 : -1];
typedef char ConversationRecord_size[sizeof(ConversationRecord) == 0x74 ? 1 : -1];
