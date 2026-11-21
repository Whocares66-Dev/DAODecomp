#pragma once

namespace Graphics {
class ResourceHandle {
public:
    int unk0;
    int unk4;
    ResourceHandle& operator=(const ResourceHandle& other);
};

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
