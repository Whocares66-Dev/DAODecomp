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

    AttrInt a0d0;                  // +0xD0
    AttrStr a0e0;                  // +0xE0
    AttrInt a108;                  // +0x108
    AttrInt a118;                  // +0x118
    AttrStr a128;                  // +0x128
    AttrStr a150;                  // +0x150
    AttrStr a178;                  // +0x178
    AttrStr a1a0;                  // +0x1A0
    AttrStr a1c8;                  // +0x1C8
    AttrStr a1f0;                  // +0x1F0
    AttrStr a218;                  // +0x218
    AttrInt a240;                  // +0x240
    AttrInt a250;                  // +0x250
    unsigned char offerInfoLoaded; // +0x260
};
typedef char PRCDownloadingContent_size[sizeof(PRCDownloadingContent) == 0x264 ? 1 : -1];
typedef char PRCDownloadingContent_a0d0[offsetof(PRCDownloadingContent, a0d0) == 0xD0 ? 1 : -1];
typedef char PRCDownloadingContent_a240[offsetof(PRCDownloadingContent, a240) == 0x240 ? 1 : -1];
