namespace GraphicsStructures {

class ObjectNode {
public:
    void CollectResourceFootprint(void* visitor);
};

}

namespace Renderer {

class Obj {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void Unk4(void* visitor);
};

class Stub {
public:
    int unk0;
    Obj* GetDword_0x0();
};

}

namespace GraphicsStructures {

struct VisitorLayout {
    char pad0[0x24];
    unsigned int flags;
};

class ObjectNodeTerrain : public ObjectNode {
public:
    char pad0[0x179];
    unsigned char flag179;
    char pad1[0x1ac - 0x17a];
    Renderer::Stub stub1ac;
    void CollectResourceFootprint(void* visitor);
};

}

// FUNCTION: 0x005B2210
void GraphicsStructures::ObjectNodeTerrain::CollectResourceFootprint(void* visitor)
{
    VisitorLayout* v = (VisitorLayout*)visitor;
    unsigned int saved = v->flags;
    if (flag179 != 0) {
        v->flags = saved | 1;
    }
    ObjectNode::CollectResourceFootprint(visitor);
    if (stub1ac.unk0 != 0) {
        stub1ac.GetDword_0x0()->Unk4(visitor);
    }
    v->flags = saved;
}
