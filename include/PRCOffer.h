#pragma once
// Drafted by tools/gen_headers.py for PRCOffer: verify and fix; every line is
// from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "PRCContent.h"
#include <stddef.h>
class AddInItem;

class PRCOffer : public PRCContent {
public:
  PRCOffer(AddInItem *item); // 0x004AD8E0
  virtual ~PRCOffer();       // override slot 4, 0x004AC4D0
  // virtual ~PRCOffer();  // override slot 2 of the table at +8, 0x004AC410
  // (not declared: secondary table) virtual ~PRCOffer();  // override slot 1 of
  // the table at +28, 0x004AC420 (not declared: secondary table) virtual
  // ~PRCOffer();  // override slot 0 of the table at +32, 0x004AC400 (not
  // declared: secondary table)

  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0D0; // +0xD0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0F8; // +0xF8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a120; // +0x120
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a148; // +0x148
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a158; // +0x158
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a180; // +0x180
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1A8; // +0x1A8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1D0; // +0x1D0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1F8; // +0x1F8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a220; // +0x220
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a248; // +0x248
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a258; // +0x258
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a268; // +0x268
  SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a290; // +0x290
  SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,
                       SmartData::NoMemberLookup, SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a2AC; // +0x2AC
  SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,
                       SmartData::NoMemberLookup, SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a2C8; // +0x2C8
  SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a2E4; // +0x2E4
  SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,
                       SmartData::NoMemberLookup, SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a300; // +0x300
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a31C; // +0x31C
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a32C; // +0x32C
};
typedef char PRCOffer_off_a0D0[offsetof(PRCOffer, a0D0) == 0xD0 ? 1 : -1];
typedef char PRCOffer_off_a0F8[offsetof(PRCOffer, a0F8) == 0xF8 ? 1 : -1];
typedef char PRCOffer_off_a120[offsetof(PRCOffer, a120) == 0x120 ? 1 : -1];
typedef char PRCOffer_off_a148[offsetof(PRCOffer, a148) == 0x148 ? 1 : -1];
typedef char PRCOffer_off_a158[offsetof(PRCOffer, a158) == 0x158 ? 1 : -1];
typedef char PRCOffer_off_a180[offsetof(PRCOffer, a180) == 0x180 ? 1 : -1];
typedef char PRCOffer_off_a1A8[offsetof(PRCOffer, a1A8) == 0x1A8 ? 1 : -1];
typedef char PRCOffer_off_a1D0[offsetof(PRCOffer, a1D0) == 0x1D0 ? 1 : -1];
typedef char PRCOffer_off_a1F8[offsetof(PRCOffer, a1F8) == 0x1F8 ? 1 : -1];
typedef char PRCOffer_off_a220[offsetof(PRCOffer, a220) == 0x220 ? 1 : -1];
typedef char PRCOffer_off_a248[offsetof(PRCOffer, a248) == 0x248 ? 1 : -1];
typedef char PRCOffer_off_a258[offsetof(PRCOffer, a258) == 0x258 ? 1 : -1];
typedef char PRCOffer_off_a268[offsetof(PRCOffer, a268) == 0x268 ? 1 : -1];
typedef char PRCOffer_off_a290[offsetof(PRCOffer, a290) == 0x290 ? 1 : -1];
typedef char PRCOffer_off_a2AC[offsetof(PRCOffer, a2AC) == 0x2AC ? 1 : -1];
typedef char PRCOffer_off_a2C8[offsetof(PRCOffer, a2C8) == 0x2C8 ? 1 : -1];
typedef char PRCOffer_off_a2E4[offsetof(PRCOffer, a2E4) == 0x2E4 ? 1 : -1];
typedef char PRCOffer_off_a300[offsetof(PRCOffer, a300) == 0x300 ? 1 : -1];
typedef char PRCOffer_off_a31C[offsetof(PRCOffer, a31C) == 0x31C ? 1 : -1];
typedef char PRCOffer_off_a32C[offsetof(PRCOffer, a32C) == 0x32C ? 1 : -1];
