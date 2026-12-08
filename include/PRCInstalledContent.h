#pragma once
// Drafted by tools/gen_headers.py for PRCInstalledContent: verify and fix;
// every line is from what matched files prove. sizeof 0x2DC (structs.csv /
// matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "PRCContent.h"
#include <stddef.h>
class AddInRecord;

class PRCInstalledContent : public PRCContent
{
  public:
    virtual ~PRCInstalledContent(); // override slot 4, 0x004AC4B0
    // virtual ~PRCInstalledContent();  // override slot 2 of the table at +8,
    // 0x004AC230 (not declared: secondary table) virtual ~PRCInstalledContent();
    // // override slot 1 of the table at +28, 0x004AC240 (not declared: secondary
    // table) virtual ~PRCInstalledContent();  // override slot 0 of the table at
    // +32, 0x004AC220 (not declared: secondary table)
    PRCInstalledContent(AddInRecord &record); // 0x004ACB90

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        aD0;                                               // +0xD0
    SmartData::Attribute<ECBase::ECString> microContentId; // +0xF8
    SmartData::Attribute<bool> status;                     // +0x120
    SmartData::Attribute<bool> hadAuthenticationFailures;  // +0x130
    SmartData::Attribute<bool> requiresAuthorization;      // +0x140
    SmartData::Attribute<bool> authorized;                 // +0x150
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a160; // +0x160
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a188; // +0x188
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1B0; // +0x1B0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1D8; // +0x1D8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a200; // +0x200
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a228; // +0x228
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a250; // +0x250
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a278; // +0x278
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a294; // +0x294
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a2B0; // +0x2B0
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a2CC; // +0x2CC
};
