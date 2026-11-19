namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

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
    unsigned char flag1D;
    int usage20;
};

class MaterialParamVector4Array : public MaterialParam {
public:
    MaterialParamVector4Array(const void* name);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
};
}

// FUNCTION: 0x00510030
Graphics::MaterialParamVector4Array::MaterialParamVector4Array(const void* name)
    : MaterialParam(0)
{
    SetName((void*)name);
}
