#pragma once
#include "GFxImageCreator.h"
class GImageInfoBase;

class EclipseGFxImageCreator : public GFxImageCreator
{
  public:
    virtual GImageInfoBase *CreateImage(const GFxImageCreateInfo &createInfo); // override slot 1, matched, 0x00512310
};
