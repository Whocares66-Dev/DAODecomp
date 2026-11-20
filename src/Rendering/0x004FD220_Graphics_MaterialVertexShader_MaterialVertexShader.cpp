namespace Graphics {

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class Driver {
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
    virtual void unkSlot35();
    virtual void unkSlot36(void* value);
};

Driver* __cdecl GetSubmitDriver();

}

namespace Multithreading {

class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    char pad0[0x14 - 4];
    unsigned int strongCount;
};

template<class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    ~SynchSafePointerList();
};



}

namespace Graphics {

class MaterialShader : public IMemoryFootprint {
public:
    char pad0[0x30 - 4];
    virtual bool Bind() = 0;
    virtual bool IsValid() = 0;
    virtual void GetTechnique() = 0;
    virtual ~MaterialShader();
};

class MaterialVertexShader : public MaterialShader, public Multithreading::SynchSafePointerList<MaterialVertexShader> {
public:
    virtual void Create();
    virtual ~MaterialVertexShader();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual bool Bind();
    virtual bool IsValid();
};

}

// FUNCTION: 0x004FD220
Graphics::MaterialVertexShader::~MaterialVertexShader()
{

    if (*(void**)((char*)this + 0x34) != 0) {
        GetSubmitDriver()->unkSlot36(*(void**)((char*)this + 0x34));
    }
}


