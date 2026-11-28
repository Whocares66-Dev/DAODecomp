#pragma once
// sizeof 0x90 (the allocation 0x00690694 pushes 0x90), 0 virtual slots own, 1
// overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class Response : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x0068D420 stores none of Response's vftables (vftable 0x00B0E1B8, _at_8
    // 0x00B0E1A8, _at_1c 0x00B0E14C, _at_20 0x00B0E138; stored only by the
    // constructor 0x0068D2A0), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four. (implicit)
    // virtual ~Response();  // override slot 4, scalar deleting destructor
    // 0x0068D490 virtual ~Response();  // override slot 2 of the table at +8,
    // 0x0068D410 (not declared: secondary table) virtual ~Response();  //
    // override slot 1 of the table at +28, 0x0068D3F0 (not declared: secondary
    // table) virtual ~Response();  // override slot 0 of the table at +32,
    // 0x0068D400 (not declared: secondary table) text goes straight to
    // Attribute<ECString>::Attribute(const ECString&) 0x00403280, icon to
    // Attribute<int>::Attribute 0x00403510.
    Response(const ECBase::ECString &text, int icon); // 0x0068D2A0

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrStr; // +0x58
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrInt; // +0x80
                 // ends at +0x90: the allocation 0x00690694 pushes 0x90 and the constructor
                 // 0x0068D2A0 writes nothing past attrInt
};
typedef char Response_off_attrStr[offsetof(Response, attrStr) == 0x58 ? 1 : -1];
typedef char Response_off_attrInt[offsetof(Response, attrInt) == 0x80 ? 1 : -1];
typedef char Response_size[sizeof(Response) == 0x90 ? 1 : -1];
