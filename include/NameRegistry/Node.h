#pragma once
#include "Resources.h"

namespace std {

}



namespace NameRegistry {
class Node {
public:
    std::wstring name;
    Resources* res;
    int pad1[7];
    ~Node();
};
}
