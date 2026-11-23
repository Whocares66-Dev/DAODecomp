#pragma once
#include "Resources.h"





namespace NameRegistry {
class Node {
public:
    std::wstring name;
    Resources* res;
    int pad1[7];
    ~Node();
};
}
