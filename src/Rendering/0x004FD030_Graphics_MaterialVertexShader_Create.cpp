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
    virtual void unkSlot36(void* value);
};

void* __cdecl GetSubmitDriver();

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
    virtual void* unkSlot35(void* data);
};

class Resources {
public:
    void* Data();
    int Size();
    ~Resources();
};

class MaterialVertexShader {
public:
    char pad0[0x20];
    ResourceOwner* unk20;
    char pad1[0x34 - 0x24];
    void* unk34;
    int unk38;
    bool Create(Resources resource);
};

}

// FUNCTION: 0x004FD030
bool Graphics::MaterialVertexShader::Create(Resources resource)
{
    if (unk34 != 0) {
        Driver* driver = (Driver*)GetSubmitDriver();
        driver->unkSlot36(unk34);
        unk34 = 0;
    }
    unk34 = unk20->unkSlot35(resource.Data());
    unk38 = resource.Size();
    return true;
}
