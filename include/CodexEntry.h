#pragma once
// sizeof 0x100 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>
class TlkString;
namespace ECBase
{
class ECString;
}

class CodexEntry : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x006F2B80 stores none of CodexEntry's vftables (vftable 0x00B14730, _at_8
    // 0x00B14720, _at_1c 0x00B146C4, _at_20 0x00B146AC; stored only by the
    // constructor 0x006F2810), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four. (implicit)
    // virtual ~CodexEntry();  // override slot 4, scalar deleting destructor
    // 0x006F2C30 virtual ~CodexEntry();  // override slot 2 of the table at +8,
    // 0x006F2B70 (not declared: secondary table) virtual ~CodexEntry();  //
    // override slot 1 of the table at +28, 0x006F2B50 (not declared: secondary
    // table) virtual ~CodexEntry();  // override slot 0 of the table at +32,
    // 0x006F2B60 (not declared: secondary table) rr and nm go straight to
    // Attribute<ECString>::Attribute 0x00403280 and
    // Attribute<TlkString>::Attribute 0x005DDCD0
    CodexEntry(const ECBase::ECString &rr, const TlkString &nm); // 0x006F2810
    void SetDescription(unsigned int index, const TlkString &text,
                        bool markUpdated); // 0x006F2C50

    SmartData::Attribute<ECBase::ECString> resRef; // +0x58
    SmartData::Attribute<TlkString> name;          // +0x80 structs.csv
    SmartData::Attribute<int> index;               // +0xB4 structs.csv
    SmartData::Attribute<bool> locked;             // +0xC4 structs.csv
    SmartData::Attribute<bool> updated;            // +0xD4
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString> >,
                         SmartData::IndexedMemberLookup>
        descriptions; // +0xE4 structs.csv (~CodexEntry 0x006F2B80:
                      // ~Attribute<...,IndexedMemberLookup,...> 0x006F0BD0)
};
typedef char CodexEntry_size[sizeof(CodexEntry) == 0x100 ? 1 : -1];
typedef char CodexEntry_off_resRef[offsetof(CodexEntry, resRef) == 0x58 ? 1 : -1];
typedef char CodexEntry_off_name[offsetof(CodexEntry, name) == 0x80 ? 1 : -1];
typedef char CodexEntry_off_index[offsetof(CodexEntry, index) == 0xB4 ? 1 : -1];
typedef char CodexEntry_off_locked[offsetof(CodexEntry, locked) == 0xC4 ? 1 : -1];
typedef char CodexEntry_off_updated[offsetof(CodexEntry, updated) == 0xD4 ? 1 : -1];
typedef char CodexEntry_off_descriptions[offsetof(CodexEntry, descriptions) == 0xE4 ? 1 : -1];
typedef char CodexEntry_size[sizeof(CodexEntry) == 0x100 ? 1 : -1];
