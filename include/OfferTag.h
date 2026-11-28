#pragma once
#include "ECBase/ECString.h"

struct OfferTag
{
    ECBase::ECString name;
    unsigned char coreSourcesRegistered;
    unsigned char moduleSourcesMounted;
    unsigned char offerRootRegistered;
    unsigned char detailsViewed;
    int appliedTextureQuality;
    OfferTag()
        : coreSourcesRegistered(0), moduleSourcesMounted(0), offerRootRegistered(0), detailsViewed(0),
          appliedTextureQuality(0)
    {
    }
};
