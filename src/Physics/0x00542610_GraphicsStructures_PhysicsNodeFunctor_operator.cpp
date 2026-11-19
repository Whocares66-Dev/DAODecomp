namespace GraphicsStructures {

struct NodeBase {
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2();
};

struct PhysicsNode {
    int unk0;
    NodeBase base;
};

struct PhysicsNodeFunctor {
    bool operator()(void* node);
};

// FUNCTION: 0x00542610
bool PhysicsNodeFunctor::operator()(void* node)
{
    PhysicsNode* n = (PhysicsNode*)node;
    return n->base.Slot2() != 0;
}

}
