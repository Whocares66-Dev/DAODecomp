namespace GraphicsStructures {
class ObjectNode {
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
    virtual void CopyLocalTransformFrom(ObjectNode* src);
};

class NodeAttachDependency {
public:
    int pad0[2];
    ObjectNode* targetNode;
    int pad1[8];
    ObjectNode* followerNode;
    bool Update();
};
}

// FUNCTION: 0x00568CF0
bool GraphicsStructures::NodeAttachDependency::Update()
{
    targetNode->vf6();
    followerNode->CopyLocalTransformFrom(targetNode);
    return true;
}
