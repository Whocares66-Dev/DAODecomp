#pragma once
// Drafted by tools/gen_headers.py for PartyPickerEntry: verify and fix; every
// line is from what matched files prove. sizeof 0xE4 (structs.csv / matched
// files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>
class CCCreature;

class PartyPickerEntry : public SmartData::SmartObject {
public:
  // No user-declared destructor: the original's is implicit. Its body at
  // 0x00630EA0 stores none of PartyPickerEntry's vftables (vftable 0x00B05AE0,
  // _at_8 0x00B05AD0, _at_1c 0x00B05A74, _at_20 0x00B05A5C; stored only by the
  // constructor 0x00630B80), as only VC8's compiler-generated destructor
  // compiles; a user-declared one, even empty, re-stores all four. (implicit)
  // virtual ~PartyPickerEntry();  // override slot 4, scalar deleting
  // destructor 0x00630F40 virtual ~PartyPickerEntry();  // override slot 2 of
  // the table at +8, 0x00630E80 (not declared: secondary table) virtual
  // ~PartyPickerEntry();  // override slot 1 of the table at +28, 0x00630E90
  // (not declared: secondary table) virtual ~PartyPickerEntry();  // override
  // slot 0 of the table at +32, 0x00630E70 (not declared: secondary table)
  PartyPickerEntry(); // 0x00630B80

  SmartData::Attribute<unsigned int> id;      // +0x58
  SmartData::Attribute<ECBase::ECString> tag; // +0x68 structs.csv
  SmartData::Attribute<int> wantState;        // +0x90
  SmartData::Attribute<TlkString> name;       // +0xA0 structs.csv
  SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>
      creature; // +0xD4 structs.csv (~PartyPickerEntry 0x00630EA0:
                // ~Attribute<CCCreature*,PointerMemberLookup,...> 0x0062F760)
};
typedef char
    PartyPickerEntry_off_id[offsetof(PartyPickerEntry, id) == 0x58 ? 1 : -1];
typedef char
    PartyPickerEntry_off_tag[offsetof(PartyPickerEntry, tag) == 0x68 ? 1 : -1];
typedef char PartyPickerEntry_off_wantState
    [offsetof(PartyPickerEntry, wantState) == 0x90 ? 1 : -1];
typedef char PartyPickerEntry_off_name[offsetof(PartyPickerEntry, name) == 0xA0
                                           ? 1
                                           : -1];
typedef char PartyPickerEntry_off_creature
    [offsetof(PartyPickerEntry, creature) == 0xD4 ? 1 : -1];
typedef char PartyPickerEntry_size[sizeof(PartyPickerEntry) == 0xE4 ? 1 : -1];
