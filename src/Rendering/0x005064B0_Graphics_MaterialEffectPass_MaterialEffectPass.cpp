namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    ~vector();
    int pad[3];
};
}

namespace Graphics {

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialPass : public IMemoryFootprint {
public:
    MaterialPass();
    virtual ~MaterialPass();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad0[24];
    bool field_0x64;
};

class MaterialEffectPass : public MaterialPass {
public:
    MaterialEffectPass();
    virtual ~MaterialEffectPass();
private:
    int pad1[43];
    void* field_0x114;
    std::vector<unsigned int> stages;
};

}

// FUNCTION: 0x005064B0
Graphics::MaterialEffectPass::MaterialEffectPass() : field_0x114(0)
{
    field_0x64 = false;
}
