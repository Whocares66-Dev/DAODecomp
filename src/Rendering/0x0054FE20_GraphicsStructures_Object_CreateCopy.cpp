// Candidate for 0x0054FE20 GraphicsStructures::Object::CreateCopy.
// The vector ctor 0x4FC640 returns `this` in eax (MSVC returns this from a ctor used as a temporary), and the
// original passes that address as Instantiate's last argument: a temporary passed by const reference.

namespace Graphics {
class IBaseObject {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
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
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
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
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
    virtual void vf30();
    virtual void vf31(void* morphRef, int zero);
};
}

namespace std {
template<class T> class vector {
public:
    vector(int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
private:
    int pad[4];
};
}

namespace GraphicsStructures {
class Object;

class ObjectBlueprint {
public:
    Object* Instantiate(void* arg, unsigned int v28, unsigned int v30, int zero, const std::vector<int>& parts);
};

class BlueprintRef {
public:
    unsigned int GetDword_0x0();
    int value;
};

class Object {
public:
    int pad0[2];
    Graphics::IBaseObject base;
    int pad1[(0x28 - 0xc) / 4];
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    int pad3;
    BlueprintRef blueprintRef;
    char pad2[0x274 - 0x3c];

    int morphRef[1];
    void* CreateCopy(void* arg);
};
}

// FUNCTION: 0x0054FE20
void* GraphicsStructures::Object::CreateCopy(void* arg)
{
    if (blueprintRef.value != 0) {
        Object* inst;
        {
            inst = ((ObjectBlueprint*)blueprintRef.GetDword_0x0())->Instantiate(arg, unk28, unk30, 0, std::vector<int>(0));
        }
        if (inst != 0) {
            Graphics::IBaseObject* b = &inst->base;
            b->vf31(&morphRef, 0);
            return b;
        }
    }
    return 0;
}
