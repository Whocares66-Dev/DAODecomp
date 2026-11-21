#pragma once

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class MaterialParam : public IMemoryFootprint {
public:
    MaterialParam(int kind);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual void* GetSamplerName(void* out);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver) = 0;
    virtual void vf18() = 0;
    virtual void vf1C();
    virtual void SetValue(const void* data, unsigned int size, void* block) = 0;
    virtual void vf24();
    virtual void GetValueSize();
    virtual ~MaterialParam();
    virtual void GetMemoryFootprint(int* own, int* children);
    void SetName(void* name);
    char pad04[0x19];
    unsigned char flag1D;
    int usage20;
};
}

namespace Graphics {
class MaterialParamVector4Array : public Graphics::MaterialParam {
public:
    virtual bool Apply(void * a, void * b, void * c, void * device);  /* override slot 5, not yet matched */
    virtual void vf18();  /* override slot 6, not yet matched */
    virtual void SetValue(const void* data, unsigned int size, void* block);  // override slot 8, matched, 0x00510090
    MaterialParamVector4Array(const void* name);
    static void* Create(const void* name);
};
}
