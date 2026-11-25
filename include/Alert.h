#pragma once
// Alert: RTTI base SmartData::SmartObject (+0); vftables 0x00B05460, _at_8 0x00B05450, _at_1c 0x00B053F4, _at_20 0x00B053DC.
// sizeof 0x180: AlertPool hands out 0x180-byte records (include/AlertPool.h); the members are the ones ~Alert 0x00628400
// destroys, in reverse order, which fill 0x58..0x180 without a gap.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class Alert : public SmartData::SmartObject {
public:
    Alert();  // 0x00627DD0
    // No user-declared destructor: the original's is implicit. Its body at 0x00628400 stores none of Alert's vftables
    // (stored only by the constructor 0x00627DD0), as only VC8's compiler-generated destructor compiles; a
    // user-declared one, even empty, re-stores all four.
    // (implicit) virtual ~Alert();  // override slot 4, scalar deleting destructor 0x00628570

    SmartData::Attribute<unsigned int> a58;  // +0x58 (~Attribute<unsigned int> 0x004A9770)
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup> a68;  // +0x68 (~Attribute 0x0060C180)
    SmartData::Attribute<ECBase::ECString> a78;  // +0x78
    SmartData::Attribute<ECBase::ECString> aA0;  // +0xA0
    SmartData::Attribute<ECBase::ECString> aC8;  // +0xC8
    SmartData::Attribute<bool> aF0;  // +0xF0
    SmartData::Attribute<ECBase::ECString> a100;  // +0x100
    SmartData::Attribute<ECBase::ECString> a128;  // +0x128
    SmartData::Attribute<bool> a150;  // +0x150
    SmartData::Attribute<int> a160;  // +0x160
    SmartData::Attribute<bool> a170;  // +0x170
};
typedef char Alert_off_a68[offsetof(Alert, a68) == 0x68 ? 1 : -1];
typedef char Alert_off_a78[offsetof(Alert, a78) == 0x78 ? 1 : -1];
typedef char Alert_off_aF0[offsetof(Alert, aF0) == 0xF0 ? 1 : -1];
typedef char Alert_off_a150[offsetof(Alert, a150) == 0x150 ? 1 : -1];
typedef char Alert_off_a170[offsetof(Alert, a170) == 0x170 ? 1 : -1];
typedef char Alert_size[sizeof(Alert) == 0x180 ? 1 : -1];
