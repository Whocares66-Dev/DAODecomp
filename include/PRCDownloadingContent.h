#pragma once
// sizeof 0x264 (proven-class-sizes).
#include <stddef.h>
#include "PRCContent.h"
#include "ECBase/ECString.h"

class PRCDownloadingContent : public PRCContent
{
  public:
    typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        AttrInt;
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        AttrStr;

    virtual ~PRCDownloadingContent(); // slot 4, 0x004AAA20 (scalar deleting)

    PRCDownloadingContent(ECBase::ECString *contentId, int status, int percent,
                          int requestId); // 0x004A9DE0

    AttrInt dadmRequestId;         // +0xD0
    AttrStr name;                  // +0xE0
    AttrInt downloadStatus;        // +0x108
    AttrInt downloadPercent;       // +0x118
    AttrStr image;                 // +0x128
    AttrStr title;                 // +0x150
    AttrStr rating;                // +0x178
    AttrStr publisher;             // +0x1A0
    AttrStr releaseDate;           // +0x1C8
    AttrStr description;           // +0x1F0
    AttrStr fileSize;              // +0x218
    AttrInt downloadFailCount;     // +0x240
    AttrInt installFailCount;      // +0x250
    unsigned char offerInfoLoaded; // +0x260
};
