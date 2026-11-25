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
    void Clear() const;  // 0x004F3500: the const overload the override's Rebuild calls
    void* GetDword_0x0();  // 0x004621C0: folded `mov eax,[ecx]` getter (reads data)
    void Resize(unsigned int count);
    PassBinding* data;
    unsigned int count;
};
}
