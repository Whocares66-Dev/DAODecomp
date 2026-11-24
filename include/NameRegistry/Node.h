#pragma once
#include "ECBase/ECString.h"
class Resources;
#include "../NameRegistry.h"





class NameRegistry::Node {
public:
    ECBase::ECString name;
    Resources* res;
    int pad1[7];
    ~Node();
};
