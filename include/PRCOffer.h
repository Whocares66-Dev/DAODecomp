#pragma once
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "PRCContent.h"
class AddInItem;

class PRCOffer : public PRCContent
{
  public:
    PRCOffer(AddInItem *item); // 0x004AD8E0
    virtual ~PRCOffer();       // 0x004AC250, deleting destructor at 0x004AC4D0

    SmartData::Attribute<ECBase::ECString> id;                                               // +0xD0
    SmartData::Attribute<ECBase::ECString> title;                                            // +0xF8
    SmartData::Attribute<ECBase::ECString> releaseDate;                                      // +0x120
    SmartData::Attribute<unsigned int> languages;                                            // +0x148
    SmartData::Attribute<ECBase::ECString> version;                                          // +0x158
    SmartData::Attribute<ECBase::ECString> publisher;                                        // +0x180
    SmartData::Attribute<ECBase::ECString> rating;                                           // +0x1A8
    SmartData::Attribute<ECBase::ECString> ratingDescription;                                // +0x1D0
    SmartData::Attribute<ECBase::ECString> description;                                      // +0x1F8
    SmartData::Attribute<ECBase::ECString> image;                                            // +0x220
    SmartData::Attribute<int> price;                                                         // +0x248
    SmartData::Attribute<int> presentationFlags;                                             // +0x258
    SmartData::Attribute<ECBase::ECString> comments;                                         // +0x268
    SmartData::Attribute<ECBase::ECDynArray<int> > prerequisites;                            // +0x290
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString> > prerequisiteMicroContentIds; // +0x2AC
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString> > prerequisiteTitles;          // +0x2C8
    SmartData::Attribute<ECBase::ECDynArray<int> > prcIds;                                   // +0x2E4
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString> > prcMicroContentIds;          // +0x300
    SmartData::Attribute<bool> a31C;                                                         // +0x31C
    SmartData::Attribute<ECBase::ECString> fileSize;                                         // +0x32C
};
