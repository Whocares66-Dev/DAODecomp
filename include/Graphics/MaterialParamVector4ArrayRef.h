#pragma once

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Graphics {
class MaterialParam : public Graphics::IMemoryFootprint {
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
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    void SetName(void* name);
    char pad0[0x19];
    unsigned char flag;   // +0x1D
    char pad1[2];
    int usage;            // +0x20
};
}

namespace Graphics {
class MaterialParamRef : public Graphics::MaterialParam {
public:
    MaterialParamRef(const void* name);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    unsigned size;        // +0x24
    const void* data;     // +0x28
};
}

namespace Graphics {
class MaterialParamVector4ArrayRef : public Graphics::MaterialParamRef {
public:
    virtual bool Apply(void * a, void * b, void * c, void * device);  /* override slot 5, not yet matched */
    virtual void vf18();  /* override slot 6, not yet matched */
    virtual void SetValue(const void* data, unsigned int size, void* block);  // override slot 8, matched, 0x00510090
    MaterialParamVector4ArrayRef(const void* name) : MaterialParamRef(name) {}
    static void* Create(const void* name);
};
}
