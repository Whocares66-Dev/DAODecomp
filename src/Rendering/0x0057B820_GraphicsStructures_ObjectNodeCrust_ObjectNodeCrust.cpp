#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
};

}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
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
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* GetBlueprintValue();
};

class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    int pad0[(0x180 - 0x10) / 4 - 0];
};

class ObjectNodeCrust : public ObjectNode {
public:
    ObjectNodeCrust(void* owner, void* blueprint);
    int unk180;
    void* unk184;
};
}

// FUNCTION: 0x0057B820
GraphicsStructures::ObjectNodeCrust::ObjectNodeCrust(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint)
{
    unk184 = 0;
    unk180 = (int)((ObjectNodeBlueprint*)blueprint)->GetBlueprintValue();
}
