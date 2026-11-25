#pragma once
// GUI::GUIPaperdoll::TattooEntry and GUI::GUIPaperdoll::CharData, the nested classes of GUIPaperdoll, defined here
// because GUI/GUIPaperdoll.h is the flat view that avoids SmartData; they move into the class body with the real class.
#include "GUI/GUIPaperdoll.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <string>
#include <stddef.h>

namespace GUI {
// One tattoo of the list BuildTattooList (0x00804390) fills: the name, then its component (0x20 bytes).
class GUIPaperdoll::TattooEntry {
public:
    std::wstring name;  // +0x0
    int component;  // +0x1C
};

// A saved character of the seeded-characters list (0x158 bytes: the allocation at 0x007BB293, then CharData() 0x007B7A60).
class GUIPaperdoll::CharData : public SmartData::SmartObject {
public:
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStr;
    typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
    typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUChar;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrIntArr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUIntArr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloatArr;
    CharData();  // 0x007B7A60
    CharData(const CharData& other);  // 0x007B7FE0
    // No user-declared destructor: the original's is implicit. Its body at 0x007B6FD0 stores none of CharData's vftables
    // (vftable 0x00B21BC8, _at_8 0x00B21BB8, _at_1c 0x00B21B5C, _at_20 0x00B21B48; stored only by the constructors 0x007B7A60, 0x007B7FE0),
    // as only VC8's compiler-generated destructor compiles; a user-declared one, even empty, re-stores all four.
    // (implicit) virtual ~CharData();  // override slot 4, scalar deleting destructor 0x007B7FC0
    AttrUChar a58;  // +0x58 "Gender"
    AttrInt a68;  // +0x68 "Race"
    AttrInt a78;  // +0x78 "Class"
    AttrInt a88;  // +0x88 "Background"
    AttrStr a98;  // +0x98 "Name"
    AttrUIntArr aC0;  // +0xC0 "AttributeIDs"
    AttrIntArr aDC;  // +0xDC "AttributePoints"
    AttrIntArr aF8;  // +0xF8 "Abilities"
    AttrFloatArr a114;  // +0x114
    AttrStr a130;  // +0x130 "Filename"
};
}
typedef char GUI__GUIPaperdoll_TattooEntry_size[sizeof(GUI::GUIPaperdoll::TattooEntry) == 0x20 ? 1 : -1];
typedef char GUI__GUIPaperdoll_TattooEntry_off_component[offsetof(GUI::GUIPaperdoll::TattooEntry, component) == 0x1C ? 1 : -1];
typedef char GUI__GUIPaperdoll_CharData_size[sizeof(GUI::GUIPaperdoll::CharData) == 0x158 ? 1 : -1];
typedef char GUI__GUIPaperdoll_CharData_off_a130[offsetof(GUI::GUIPaperdoll::CharData, a130) == 0x130 ? 1 : -1];
typedef char GUI__GUIPaperdoll_CharData_off_aC0[offsetof(GUI::GUIPaperdoll::CharData, aC0) == 0xC0 ? 1 : -1];
