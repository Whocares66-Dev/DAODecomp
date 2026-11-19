namespace GraphicsStructures {

class ObjectNode {
public:
    void CollectResourceFootprint(void* visitor);
};

class ObjectNodeEmitterBlueprint {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void CollectResourceFootprint(void* visitor);
};

class ObjectNodeEmitter : public ObjectNode {
public:
    int pad0[0x310 / 4];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
    void CollectResourceFootprint(void* context);
};

}

// FUNCTION: 0x0053EB80
void GraphicsStructures::ObjectNodeEmitter::CollectResourceFootprint(void* context)
{
    int* ctx = (int*)context;
    int saved = ctx[9];
    ctx[9] = 4;
    ObjectNode::CollectResourceFootprint(context);
    if (emitterBlueprint) {
        emitterBlueprint->CollectResourceFootprint(context);
    }
    ctx[9] = saved;
}
