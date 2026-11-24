#pragma once
#include "Resources.h"





namespace NameRegistry {
class Node {
public:
    ECBase::ECString name;
    Resources* res;
    int pad1[7];
    ~Node();
};
}
