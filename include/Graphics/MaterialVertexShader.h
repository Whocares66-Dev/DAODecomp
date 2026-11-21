#pragma once

namespace Graphics {
class VertexParams;
class ResourceOwner {
public:
    virtual void unkSlot00();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void unkSlot12();
    virtual void unkSlot13();
    virtual void unkSlot14();
    virtual void unkSlot15();
    virtual void unkSlot16();
    virtual void unkSlot17();
    virtual void unkSlot18();
    virtual void unkSlot19();
    virtual void unkSlot20();
    virtual void unkSlot21();
    virtual void unkSlot22();
    virtual void unkSlot23();
    virtual void unkSlot24();
    virtual void unkSlot25();
    virtual void unkSlot26();
    virtual void unkSlot27();
    virtual void unkSlot28();
    virtual void unkSlot29();
    virtual void unkSlot30();
    virtual void unkSlot31();
    virtual void unkSlot32();
    virtual void unkSlot33();
    virtual void unkSlot34();
    virtual VertexParams* unkSlot35(void* data);
};
}

namespace Graphics {
class Resources {
public:
    void* Data();
    int Size();
    ~Resources();
};
}

namespace std { class wstring; }
namespace Graphics { class VertexParams; }
namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    unsigned int unk04, unk08, unk0C, strongCount;
    char pad14[0x24];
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
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
class MaterialShader : public IMemoryFootprint {
public:
    MaterialShader(std::wstring*, int);
    virtual bool Bind() = 0;
    virtual bool IsValid() = 0;
    virtual void GetTechnique() = 0;
    virtual ~MaterialShader();
    char pad0[0x1c];
    ResourceOwner* unk20;
    char pad24[0xc];
};
class MaterialVertexShader : public MaterialShader, public Multithreading::SynchSafePointerList<MaterialVertexShader> {
public:
    MaterialVertexShader(std::wstring*);
    virtual ~MaterialVertexShader();
    virtual void GetMemoryFootprint(int*, int*);
    virtual bool Bind();
    virtual bool IsValid();
    virtual void GetTechnique();
    virtual bool Create(Resources resource);
    void ApplyParameters(void* arg);
    union { VertexParams* unk34; VertexParams* unk04; };
    int unk38;
};
}
