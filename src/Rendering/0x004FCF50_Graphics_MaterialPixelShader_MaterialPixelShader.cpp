namespace std { class wstring; }
namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int pad[8];
};
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
};
class MaterialShader : public IMemoryFootprint {
public:
    MaterialShader(std::wstring*, int);
    virtual ~MaterialShader();
    virtual bool Bind();
    virtual bool IsValid();
    virtual int GetTechnique();
    int pad[11];
};
class ShaderParameterSet;
class Resources;
class MaterialPixelShader : public MaterialShader, public Multithreading::SynchSafePointerList<MaterialPixelShader> {
public:
    MaterialPixelShader(std::wstring*);
    virtual ~MaterialPixelShader();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual bool Bind();
    virtual bool IsValid();
    virtual bool Create(Resources resource);
    ShaderParameterSet* unk34;
    unsigned int unk38;
};
}
// FUNCTION: 0x004FCF50
Graphics::MaterialPixelShader::MaterialPixelShader(std::wstring* name) : MaterialShader(name, 2)
{
    unk34 = 0;
}

