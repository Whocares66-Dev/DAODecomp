#pragma once
// Drafted by tools/gen_headers.py for PartyMemberApproval: verify and fix;
// every line is from what matched files prove. sizeof 0xAC (structs.csv /
// matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "TlkString.h"
#include <stddef.h>

class PartyMemberApproval : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x00630790 stores none of PartyMemberApproval's vftables (vftable
    // 0x00B05A28, _at_8 0x00B05A18, _at_1c 0x00B059BC, _at_20 0x00B059A8; stored
    // only by the constructor 0x00630580), as only VC8's compiler-generated
    // destructor compiles; a user-declared one, even empty, re-stores all four.
    // (implicit) virtual ~PartyMemberApproval();  // override slot 4, scalar
    // deleting destructor 0x006315A0 virtual ~PartyMemberApproval();  // override
    // slot 2 of the table at +8, 0x00630770 (not declared: secondary table)
    // virtual ~PartyMemberApproval();  // override slot 1 of the table at +28,
    // 0x00630780 (not declared: secondary table) virtual ~PartyMemberApproval();
    // // override slot 0 of the table at +32, 0x00630760 (not declared: secondary
    // table)
    PartyMemberApproval(); // 0x00630580

    SmartData::Attribute<unsigned int> objectId; // +0x58 structs.csv
    SmartData::Attribute<int> approval;          // +0x68 (~PartyMemberApproval 0x00630790:
                                                 // ~Attribute<int> 0x004039F0)
    SmartData::Attribute<TlkString> desc;        // +0x78 structs.csv
};
typedef char PartyMemberApproval_off_objectId[offsetof(PartyMemberApproval, objectId) == 0x58 ? 1 : -1];
typedef char PartyMemberApproval_off_approval[offsetof(PartyMemberApproval, approval) == 0x68 ? 1 : -1];
typedef char PartyMemberApproval_off_desc[offsetof(PartyMemberApproval, desc) == 0x78 ? 1 : -1];
typedef char PartyMemberApproval_size[sizeof(PartyMemberApproval) == 0xAC ? 1 : -1];
