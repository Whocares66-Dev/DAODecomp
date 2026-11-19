namespace Graphics {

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

class Resources {
public:
    int pad;
    void* Data();
    int Size();
    ~Resources();
};

class MaterialPixelShader {
public:
    bool Create(Resources resource);
private:
    char pad0[0x20];
    ResourceHolder* unk20;
    char pad24[0x10];
    void* unk34;
    unsigned int unk38;
};

}

// FUNCTION: 0x004FCBE0
bool Graphics::MaterialPixelShader::Create(Resources resource)
{
    if (unk34 != 0) {
        Driver* drv = (Driver*)GetSubmitDriver();
        drv->vf36(unk34);
        unk34 = 0;
    }
    unk34 = unk20->vf33(resource.Data());
    unk38 = resource.Size();
    return true;
}
