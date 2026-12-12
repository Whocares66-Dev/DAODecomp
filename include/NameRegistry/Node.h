#pragma once
#include "ECBase/ECString.h"
#include "../NameRegistry.h"

class Resources;

class NameRegistry::Node
{
  public:
    ECBase::ECString name;
    Resources *res;
    int pad1[7];
    ~Node();
};
