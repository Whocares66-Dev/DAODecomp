#pragma once
// sizeof 0x1A8 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "TlkString.h"
#include <stddef.h>

class JournalEntry : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x006EC320 stores none of JournalEntry's vftables (vftable 0x00B13E48,
    // _at_8 0x00B13E38, _at_1c 0x00B13DDC, _at_20 0x00B13DC8; stored only by the
    // constructor 0x006EBD60), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four.
    // SmartObject's own vftable 0x00AFFC40 is stored by ~SmartObject 0x005C5B30,
    // so the bases are not novtable. (implicit) virtual ~JournalEntry();  //
    // override slot 4, scalar deleting destructor 0x006EC400 virtual
    // ~JournalEntry();  // override slot 2 of the table at +8, 0x006EC310 (not
    // declared: secondary table) virtual ~JournalEntry();  // override slot 1 of
    // the table at +28, 0x006EC2F0 (not declared: secondary table) virtual
    // ~JournalEntry();  // override slot 0 of the table at +32, 0x006EC300 (not
    // declared: secondary table)
    JournalEntry(); // 0x006EBD60

    SmartData::Attribute<ECBase::ECString> resRef; // +0x58
    SmartData::Attribute<TlkString> title;         // +0x80 (built from a LocString by Attribute<TlkString>::Attribute
                                                   // 0x005DDCD0 in 0x006EBD60, destroyed by
                                                   // Attribute<TlkString>::~Attribute 0x005DDEF0 in 0x006EC320)
    SmartData::Attribute<TlkString> description;   // +0xB4
    SmartData::Attribute<ECBase::ECString> parentPlot; // +0xE8
    SmartData::Attribute<ECBase::ECString> areaTag;    // +0x110
    SmartData::Attribute<bool> completed;              // +0x138
    SmartData::Attribute<ECBase::ECString> name;       // +0x148
    SmartData::Attribute<bool> updated;                // +0x170
    SmartData::Attribute<ECBase::ECString> offerId;    // +0x180
};
typedef char JournalEntry_off_resRef[offsetof(JournalEntry, resRef) == 0x58 ? 1 : -1];
typedef char JournalEntry_off_title[offsetof(JournalEntry, title) == 0x80 ? 1 : -1];
typedef char JournalEntry_off_description[offsetof(JournalEntry, description) == 0xB4 ? 1 : -1];
typedef char JournalEntry_off_parentPlot[offsetof(JournalEntry, parentPlot) == 0xE8 ? 1 : -1];
typedef char JournalEntry_off_areaTag[offsetof(JournalEntry, areaTag) == 0x110 ? 1 : -1];
typedef char JournalEntry_off_completed[offsetof(JournalEntry, completed) == 0x138 ? 1 : -1];
typedef char JournalEntry_off_name[offsetof(JournalEntry, name) == 0x148 ? 1 : -1];
typedef char JournalEntry_off_updated[offsetof(JournalEntry, updated) == 0x170 ? 1 : -1];
typedef char JournalEntry_off_offerId[offsetof(JournalEntry, offerId) == 0x180 ? 1 : -1];
typedef char JournalEntry_size[sizeof(JournalEntry) == 0x1A8 ? 1 : -1];
