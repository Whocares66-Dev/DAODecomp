#pragma once

#include "GFxResourceData/DataInterface.h"
class GFxLoadStates;

class GFxGradientImageResourceCreator : public GFxResourceData::DataInterface
{
  public:
    typedef GFxResourceData::DataHandle DataHandle;
    virtual bool CreateResource(DataHandle, GFxResourceBindData *, GFxLoadStates *) const;
};
