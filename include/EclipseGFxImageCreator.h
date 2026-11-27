#pragma once
#include "GFxImageCreator.h"

class EclipseGFxImageCreator : public GFxImageCreator {
public:
  virtual void *CreateImage(
      GUI::ImageCreateInfo &createInfo); // override slot 1, matched, 0x00512310
};
