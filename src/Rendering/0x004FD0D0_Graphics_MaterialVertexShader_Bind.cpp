// Candidate for 0x004FD0D0 Graphics::MaterialVertexShader::Bind.

namespace Graphics {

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
    virtual void unkSlot36();
    virtual void unkSlot37();
    virtual void unkSlot38(void* value);
};

void* __cdecl GetCurrentDriver();

class MaterialVertexShader {
public:
    char pad0[0x34];
    void* unk34;
    bool Bind();
};

}

// FUNCTION: 0x004FD0D0
bool Graphics::MaterialVertexShader::Bind()
{
    Driver* driver = (Driver*)GetCurrentDriver();
    driver->unkSlot38(unk34);
    return true;
}
