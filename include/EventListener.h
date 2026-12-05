#pragma once

#include "ECBase/ECDynArray.h"

class CResGFF;

class EventListener
{
  public:
    EventListener();
    int ReadFromGff3(CResGFF *resGff, unsigned int *structRef);

    int eventType;
    ECBase::ECDynArray<int> objects;
};
