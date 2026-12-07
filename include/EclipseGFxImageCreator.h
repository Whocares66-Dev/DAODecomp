#pragma once
#include "GFxImageCreator.h"

class EclipseGFxImageCreator : public GFxImageCreator
{
  public:
    virtual void *CreateImage(const GFxImageCreateInfo &createInfo); // override slot 1, matched, 0x00512310
};
