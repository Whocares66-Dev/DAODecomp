namespace Graphics {

class ShaderParameterSet {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual char vf9();
};

class Driver {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(void* handle);
};

void* GetSubmitDriver();

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* total, unsigned int* video) = 0;
};

class MaterialShader : public IMemoryFootprint {
public:
    virtual bool Bind() = 0;
    virtual bool IsValid() = 0;
    virtual void GetTechnique();
    virtual ~MaterialShader();
private:
    char pad4[0x2c];
};

}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int pad[12];
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerList();
};
}

namespace Graphics {

class Resources;

class MaterialPixelShader : public MaterialShader, public Multithreading::SynchSafePointerList<MaterialPixelShader> {
public:
    virtual bool Create(Resources* resource);
    virtual ~MaterialPixelShader();
    virtual void GetMemoryFootprint(unsigned int* total, unsigned int* video);
    virtual bool Bind();
    virtual bool IsValid();
private:
    ShaderParameterSet* unk34;
    unsigned int unk38;
};

}

// FUNCTION: 0x004FCE20
Graphics::MaterialPixelShader::~MaterialPixelShader()
{
    if (unk34 != 0) {
        if (unk34->vf9() == 1) {
            ((Driver*)GetSubmitDriver())->vf36(unk34);
        }
    }
}
