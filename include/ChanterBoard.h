#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include "ChanterEntry.h"
class ChanterEntry;

class ChanterBoard : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x006F32D0 stores none of ChanterBoard's vftables (vftable 0x00B148C0,
    // _at_8 0x00B148B0, _at_1c 0x00B14854, _at_20 0x00B14840; stored only by the
    // constructor 0x006F3070), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four. (implicit)
    // virtual ~ChanterBoard();  // override slot 4, scalar deleting destructor
    // 0x006F3350 virtual ~ChanterBoard();  // override slot 2 of the table at +8,
    // 0x006F32A0 (not declared: secondary table) virtual ~ChanterBoard();  //
    // override slot 1 of the table at +28, 0x006F32B0 (not declared: secondary
    // table) virtual ~ChanterBoard();  // override slot 0 of the table at +32,
    // 0x006F32C0 (not declared: secondary table)
    void AddEntry(ECBase::ECString *plotRef, int visibleFlag, int acceptedFlag,
                  bool accepted); // 0x006F3370
    ChanterBoard();               // 0x006F3070

    SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification>
        chanterEntries; // +0x58 (destroyed by ~ChanterBoard 0x006F32D0: ~Attribute
                        // 0x006EF6F0)
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        header; // +0x74
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        texture; // +0xA8
};
typedef char ChanterBoard_off_chanterEntries[offsetof(ChanterBoard, chanterEntries) == 0x58 ? 1 : -1];
typedef char ChanterBoard_off_header[offsetof(ChanterBoard, header) == 0x74 ? 1 : -1];
typedef char ChanterBoard_off_texture[offsetof(ChanterBoard, texture) == 0xA8 ? 1 : -1];
