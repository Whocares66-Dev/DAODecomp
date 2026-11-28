#pragma once
#include "ECBase/ECString.h"

struct AreaBox
{
    float f0, f1, f2;
};
struct AreaNamed
{
    float f0, f1, f2;
};

class AreaEntry
{
  public:
    AreaBox box;
    AreaNamed named;
    ECBase::ECString name;
    ECBase::ECString path;
    AreaEntry();
    ~AreaEntry();
};
