#pragma once
// sizeof 0xE8 (the allocation 0x00693FD2 pushes 0xE8), 0 virtual slots own, 1
// overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>
class LocString;

class Tutorial : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x00693590 stores none of Tutorial's vftables (vftable 0x00B0E9A0, _at_8
    // 0x00B0E990, _at_1c 0x00B0E934, _at_20 0x00B0E920; stored only by the
    // constructor 0x00693390), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four.
    // SmartObject's own vftable 0x00AFFC40 is stored by ~SmartObject 0x005C5B30,
    // so the bases are not novtable. (implicit) virtual ~Tutorial();  // override
    // slot 4, scalar deleting destructor 0x00693610 virtual ~Tutorial();  //
    // override slot 2 of the table at +8, 0x00693580 (not declared: secondary
    // table) virtual ~Tutorial();  // override slot 1 of the table at +28,
    // 0x00693560 (not declared: secondary table) virtual ~Tutorial();  //
    // override slot 0 of the table at +32, 0x00693570 (not declared: secondary
    // table)
    Tutorial(LocString *title, LocString *text, ECBase::ECString *codexResRef); // 0x00693390

    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr58; // +0x58 (destroyed by ~Tutorial 0x00693590:
                // Attribute<TlkString>::~Attribute 0x005DDEF0)
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr8c; // +0x8C
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrC0; // +0xC0
                // ends at +0xE8: the allocation 0x00693FD2 pushes 0xE8 and the constructor
                // 0x00693390 writes nothing past attrC0
};
typedef char Tutorial_off_attr58[offsetof(Tutorial, attr58) == 0x58 ? 1 : -1];
typedef char Tutorial_off_attr8c[offsetof(Tutorial, attr8c) == 0x8C ? 1 : -1];
typedef char Tutorial_off_attrC0[offsetof(Tutorial, attrC0) == 0xC0 ? 1 : -1];
typedef char Tutorial_size[sizeof(Tutorial) == 0xE8 ? 1 : -1];
