#pragma once
#include "IExternalDeviceCaps.h"
namespace std {
template <class T> struct vector {
    int unk0, unk4, unk8, unkC;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class ExternalDeviceCaps : public IExternalDeviceCaps {
public:
    virtual ~ExternalDeviceCaps() {}
    virtual int GetTechnique() { return unk24; }
    virtual void vf08() { __asm lea eax, [ecx+4] }
    virtual int* GetValuePointer() { return reinterpret_cast<int*>(&displayModes); }
    int vf04() { return GetTechnique(); }
    void* vf0C() { return &displayModes; }
    ExternalDeviceCaps();
    std::vector<unsigned int> multisampleTypes;
    std::vector<void*> displayModes;
    int unk24;
};
}
