#pragma once
#include "ResourceHandle.h"

namespace Graphics {
class PassBinding {
public:
    PassBinding();
    ~PassBinding();
    int pass;
    ResourceHandle states;
};

class MaterialPassStateArray {
public:
    MaterialPassStateArray(unsigned int count);
    void Clear();
    void Resize(unsigned int count);
    PassBinding* data;
    unsigned int count;
};
}
