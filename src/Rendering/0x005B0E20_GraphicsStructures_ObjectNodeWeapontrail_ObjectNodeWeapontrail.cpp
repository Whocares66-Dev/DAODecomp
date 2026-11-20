namespace Graphics {
void* GetSubmitDriver();
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
};
}
namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode();
};
}
namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
};
}
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
};
class GraphicsDriver {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void DestroyStream(void* b);
};
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    int pad[10];
};
}

void operator delete(void* p);

namespace GraphicsStructures {
class VisObj;
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    int pad[(0x180 - 0x10) / 4];
};

class ObjectNodeWeapontrail : public ObjectNode, public Graphics::IRenderableNode {
public:
    virtual ~ObjectNodeWeapontrail();
    int unk1AC;
    void* segments1B0;
    VisObj* field1b4;
    VisObj* field1b8;
};
}

// FUNCTION: 0x005B0E20
GraphicsStructures::ObjectNodeWeapontrail::~ObjectNodeWeapontrail()
{
    operator delete(segments1B0);
    Graphics::GraphicsDriver* d = (Graphics::GraphicsDriver*)Graphics::GetSubmitDriver();
    d->DestroyStream(*(VisObj* volatile*)&field1b4);
    d->DestroyStream(field1b8);
}

