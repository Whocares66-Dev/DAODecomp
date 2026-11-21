#pragma once

namespace Graphics {
class ResourceHolder {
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
    virtual void* vf33(void* data);
};
}

namespace Graphics {
class Resources {
public:
    int pad;
    void* Data();
    int Size();
    ~Resources();
};
}

namespace std { class wstring; }
namespace Graphics {
class ShaderParameterSet {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual bool IsValid(); virtual void vf10();
    virtual void ApplyParameters(void* visitor);
};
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
    char pad4[0x14];
    unsigned int unk18;
    char pad1c[4];
    ResourceHolder* unk20;
    char pad24[4];
    bool unk28;
    char pad29[7];
};
}
namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int pad[13];
};
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}
namespace Graphics {
class MaterialPixelShader : public Graphics::MaterialShader, public Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader> {
public:
    virtual ~MaterialPixelShader();  // slot 0, 0x004FD000
    virtual void GetMemoryFootprint(unsigned int* total, unsigned int* video);  // override slot 1, matched, 0x004FD110
    virtual bool Bind();  // override slot 2, matched, 0x004FCC80
    virtual bool IsValid();  // override slot 3, matched, 0x004FCCA0
    virtual bool Create(Resources resource);  // new slot 5, matched, 0x004FCBE0
    void ApplyParameters(void* visitor);
    MaterialPixelShader(std::wstring*);
    ShaderParameterSet* unk34;  // +0x34 own, 3 files; also: void* unk34 (own, 1 files), int unk34 (own, 1 files), ? unk34 (own, 1 files)
    unsigned int unk38;  // +0x38 own, 7 files
};
}

