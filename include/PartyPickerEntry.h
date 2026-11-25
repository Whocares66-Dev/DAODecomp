#pragma once
// Drafted by tools/gen_headers.py for PartyPickerEntry: verify and fix; every line is from what matched files prove.
// sizeof 0xE4 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>
class CCCreature;

class PartyPickerEntry : public SmartData::SmartObject {
public:
    virtual ~PartyPickerEntry();  // override slot 4, 0x00630F40
    // virtual ~PartyPickerEntry();  // override slot 2 of the table at +8, 0x00630E80 (not declared: secondary table)
    // virtual ~PartyPickerEntry();  // override slot 1 of the table at +28, 0x00630E90 (not declared: secondary table)
    // virtual ~PartyPickerEntry();  // override slot 0 of the table at +32, 0x00630E70 (not declared: secondary table)
    PartyPickerEntry();  // 0x00630B80

    SmartData::Attribute<unsigned int> id;  // +0x58
    SmartData::Attribute<ECBase::ECString> tag;  // +0x68 structs.csv
    SmartData::Attribute<int> wantState;  // +0x90
    SmartData::Attribute<TlkString> name;  // +0xA0 structs.csv
    SmartData::Attribute<CCCreature*> creature;  // +0xD4 structs.csv
};
typedef char PartyPickerEntry_off_id[offsetof(PartyPickerEntry, id) == 0x58 ? 1 : -1];
typedef char PartyPickerEntry_off_tag[offsetof(PartyPickerEntry, tag) == 0x68 ? 1 : -1];
typedef char PartyPickerEntry_off_wantState[offsetof(PartyPickerEntry, wantState) == 0x90 ? 1 : -1];
typedef char PartyPickerEntry_off_name[offsetof(PartyPickerEntry, name) == 0xA0 ? 1 : -1];
typedef char PartyPickerEntry_off_creature[offsetof(PartyPickerEntry, creature) == 0xD4 ? 1 : -1];
typedef char PartyPickerEntry_size[sizeof(PartyPickerEntry) == 0xE4 ? 1 : -1];
