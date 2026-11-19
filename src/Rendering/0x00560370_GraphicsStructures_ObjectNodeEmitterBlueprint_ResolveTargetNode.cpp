namespace GraphicsStructures {

class Node {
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
    virtual void vslot11();
    virtual void vslot12();
    virtual int GetNodeType();
};

class Object {
public:
    void* FindRootNodeByName(const void* name);
};

class ObjectNodeEmitter {
public:
    char pad0[0x418];
    Node* targetNode;
};

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x131];
    unsigned char flags131;
    char pad1[0x288 - 0x132];
    int field288;

    void ResolveTargetNode(void* model, void* emitter);
};

}

// FUNCTION: 0x00560370
void GraphicsStructures::ObjectNodeEmitterBlueprint::ResolveTargetNode(void* model, void* emitter)
{
    if ((flags131 & 0x40) != 0) {
        Node* n = (Node*)((Object*)model)->FindRootNodeByName(&field288);
        if (n != 0 && n->GetNodeType() == 0x12) {
            ((ObjectNodeEmitter*)emitter)->targetNode = n;
        }
    }
}
