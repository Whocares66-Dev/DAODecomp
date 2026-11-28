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
namespace ECBase
{
class AddInRecord;
}

class PRCInstalledContent : public PRCContent
{
  public:
    virtual ~PRCInstalledContent(); // override slot 4, 0x004AC4B0
    // virtual ~PRCInstalledContent();  // override slot 2 of the table at +8,
    // 0x004AC230 (not declared: secondary table) virtual ~PRCInstalledContent();
    // // override slot 1 of the table at +28, 0x004AC240 (not declared: secondary
    // table) virtual ~PRCInstalledContent();  // override slot 0 of the table at
    // +32, 0x004AC220 (not declared: secondary table)
    PRCInstalledContent(ECBase::AddInRecord &record); // 0x004ACB90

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
typedef char PRCInstalledContent_off_aD0[offsetof(PRCInstalledContent, aD0) == 0xD0 ? 1 : -1];
typedef char PRCInstalledContent_off_microContentId[offsetof(PRCInstalledContent, microContentId) == 0xF8 ? 1 : -1];
typedef char PRCInstalledContent_off_status[offsetof(PRCInstalledContent, status) == 0x120 ? 1 : -1];
typedef char PRCInstalledContent_off_hadAuthenticationFailures
    [offsetof(PRCInstalledContent, hadAuthenticationFailures) == 0x130 ? 1 : -1];
typedef char PRCInstalledContent_off_requiresAuthorization[offsetof(PRCInstalledContent, requiresAuthorization) == 0x140
                                                               ? 1
                                                               : -1];
typedef char PRCInstalledContent_off_authorized[offsetof(PRCInstalledContent, authorized) == 0x150 ? 1 : -1];
typedef char PRCInstalledContent_off_a160[offsetof(PRCInstalledContent, a160) == 0x160 ? 1 : -1];
typedef char PRCInstalledContent_off_a188[offsetof(PRCInstalledContent, a188) == 0x188 ? 1 : -1];
typedef char PRCInstalledContent_off_a1B0[offsetof(PRCInstalledContent, a1B0) == 0x1B0 ? 1 : -1];
typedef char PRCInstalledContent_off_a1D8[offsetof(PRCInstalledContent, a1D8) == 0x1D8 ? 1 : -1];
typedef char PRCInstalledContent_off_a200[offsetof(PRCInstalledContent, a200) == 0x200 ? 1 : -1];
typedef char PRCInstalledContent_off_a228[offsetof(PRCInstalledContent, a228) == 0x228 ? 1 : -1];
typedef char PRCInstalledContent_off_a250[offsetof(PRCInstalledContent, a250) == 0x250 ? 1 : -1];
typedef char PRCInstalledContent_off_a278[offsetof(PRCInstalledContent, a278) == 0x278 ? 1 : -1];
typedef char PRCInstalledContent_off_a294[offsetof(PRCInstalledContent, a294) == 0x294 ? 1 : -1];
typedef char PRCInstalledContent_off_a2B0[offsetof(PRCInstalledContent, a2B0) == 0x2B0 ? 1 : -1];
typedef char PRCInstalledContent_off_a2CC[offsetof(PRCInstalledContent, a2CC) == 0x2CC ? 1 : -1];
typedef char PRCInstalledContent_size[sizeof(PRCInstalledContent) == 0x2DC ? 1 : -1];
