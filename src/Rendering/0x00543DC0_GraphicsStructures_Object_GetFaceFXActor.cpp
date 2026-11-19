namespace Graphics {
class IAnimatable {
public:
    virtual ~IAnimatable();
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
};
class IRenderable {
public:
    virtual void vf0();
};
class IBaseObject {
public:
    virtual void vf0();
};
}

namespace Physics {
class ISimulatable {
public:
    virtual void vf0();
};
}

namespace FacialAnimation {
class IFaceAnimatable {
public:
    virtual ~IFaceAnimatable();
    virtual void* GetFaceFXActor();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
};
}

struct Node {
    int pad0[0x68 / 4];
    void* faceFXActor;
};

class Stub {
public:
    Node* GetDword_0x0();
};

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    virtual void GetScene();
    virtual void SetScene();
    virtual void* vfAC();
    void* GetFaceFXActor();
};
}

// FUNCTION: 0x00543DC0
void* GraphicsStructures::Object::GetFaceFXActor()
{
    Object* obj = this;
    Stub* s = (Stub*)obj->vfAC();
    Node* n = s->GetDword_0x0();
    return n->faceFXActor;
}
