#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace std {
template<class T> class allocator;
template<class T, class A> class vector;
template<> struct vector<void*, allocator<void*> > {
    vector(unsigned int count);
    int pad[4];
    void Clear(bool release);
    void push_back(const void* value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class MaterialArtParameter : public IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual int GetType() = 0;
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
};
class MaterialArtVector4f : public MaterialArtParameter {
public:
    MaterialArtVector4f();
    virtual ~MaterialArtVector4f();
    virtual void GetMemoryFootprint(int* own, int* children);
    virtual int GetType();
    virtual void SetDefault(void* text);
    virtual bool Validate();
    virtual int* GetValuePointer();
    unsigned char flag4;
    char pad5[11];
    unsigned int unk10;
    std::vector<void*, std::allocator<void*> > items;
    unsigned char flag24;
};
}
