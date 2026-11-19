namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(int n);
    SynchSafePointer(void* object);
    ~SynchSafePointer() { Release(); }
    void* GetDword_0x0();
    void* Assign(void* target);
    void Release();
    int unk0;
    int unk4;
};
}

namespace Graphics {
class MaterialState {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void IsValid();
};
}

namespace Graphics {
class MaterialBuilderXML2 {
public:
    int unk0;
    Multithreading::SynchSafePointer data4;
    unsigned char unkC;
    Multithreading::SynchSafePointer TakeResult();
};
}

// FUNCTION: 0x0050CF00
Multithreading::SynchSafePointer Graphics::MaterialBuilderXML2::TakeResult()
{
    if (unkC == 0)
        return Multithreading::SynchSafePointer(0);
    if (data4.unk0 != 0) {
        Graphics::MaterialState* s = (Graphics::MaterialState*)data4.GetDword_0x0();
        s->IsValid();
    }
    Multithreading::SynchSafePointer local(&data4);
    unkC = 0;
    data4.Assign(0);
    return Multithreading::SynchSafePointer(&local);
}
