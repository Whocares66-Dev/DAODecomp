#pragma once

#include <string.h>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Animation {
class ModelAnimationNode : public Graphics::IMemoryFootprint {
public:
    virtual ~ModelAnimationNode();  // slot 0, 0x00815880
    virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);  // override slot 1, matched, 0x00818640
    void* SampleRotation(void* out, unsigned short time, unsigned short* cache, int unk4);
    ModelAnimationNode();
    const wchar_t* name;
    int unk8;
    int keyType;
    char pad10[0x10];
};
}

