#pragma once
#include "ECBase/ECString.h"

struct OfferTag
{
    ECBase::ECString name;
    unsigned char unk1C;
    unsigned char unk1D;
    unsigned char unk1E;
    unsigned char unk1F;
    int unk20;
    OfferTag() : unk1C(0), unk1D(0), unk1E(0), unk1F(0), unk20(0)
    {
    }
};
