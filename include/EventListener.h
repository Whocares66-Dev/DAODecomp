#pragma once

#include "ECBase/ECDynArray.h"

class CResGFF;

class EventListener
{
  public:
    EventListener();
    int ReadFromGff3(CResGFF *resGff, unsigned int *structRef);

    int eventType;
    ECBase::ECDynArray<unsigned int> objects; // +0x04, object IDs read with At at 0x006986FF
};
