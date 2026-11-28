#pragma once
// Drafted by tools/gen_headers.py for ModuleInfo: verify and fix; every line is
// from what matched files prove. sizeof 0xD0 (structs.csv / matched files), 0
// virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class ModuleInfo : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x005D6F90 stores none of ModuleInfo's vftables (vftable 0x00B005C8, _at_8
    // 0x00B005B8, _at_1c 0x00B0055C, _at_20 0x00B00548; stored only by the
    // constructor 0x005D6D90), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four. (implicit)
    // virtual ~ModuleInfo();  // override slot 4, scalar deleting destructor
    // 0x005D8070 virtual ~ModuleInfo();  // override slot 2 of the table at +8,
    // 0x005D6F80 (not declared: secondary table) virtual ~ModuleInfo();  //
    // override slot 1 of the table at +28, 0x005D6F60 (not declared: secondary
    // table) virtual ~ModuleInfo();  // override slot 0 of the table at +32,
    // 0x005D6F70 (not declared: secondary table) Each argument goes straight to
    // Attribute<ECString>::Attribute(const ECString&) 0x00403280.
    ModuleInfo(const ECBase::ECString &name, const ECBase::ECString &displayName,
               const ECBase::ECString &description); // 0x005D6D90
    static ModuleInfo *__stdcall LoadFromCif(const ECBase::ECString &path,
                                             ECBase::ECString name); // 0x005D7840

    // ~ModuleInfo 0x005D6F90 destroys three Attribute<ECString> (0x00403310) at
    // +0xA8, +0x80, +0x58: the whole 0xD0.
    SmartData::Attribute<ECBase::ECString> name;        // +0x58 registered as "Name" by 0x005D6D90
    SmartData::Attribute<ECBase::ECString> displayName; // +0x80 "DisplayName"
    SmartData::Attribute<ECBase::ECString> description; // +0xA8 "Description"
};
typedef char ModuleInfo_size[sizeof(ModuleInfo) == 0xD0 ? 1 : -1];
