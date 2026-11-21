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
    int unk4;
    int unk8;
    int unkC;
    char pad10[2];
    unsigned short unk12;
    unsigned short unk14;
    char pad16[2];
    unsigned short unk18;
    unsigned short unk1A;
    char pad1C;
    unsigned char flag;   // +0x1D
    char pad1[2];
    int usage;            // +0x20
};
}

namespace Graphics {
class MaterialParamRef : public Graphics::MaterialParam {
public:
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);  // override slot 5, matched, 0x0050F910
    virtual void vf18();  /* override slot 6, not yet matched */
    virtual void SetValue(const void* data, unsigned size, void* block);  // override slot 8, matched, 0x00510000
    MaterialParamRef(const void* name);
    static void* Create(const void* name);
    unsigned size;  // +0x24 own, 5 files [width from tsv]
    const void* data;  // +0x28 own, 5 files; also: void* data (structs.csv, 1 files)
};
}

