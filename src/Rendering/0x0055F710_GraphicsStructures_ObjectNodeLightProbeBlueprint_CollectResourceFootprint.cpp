namespace Stub {
class ICollectorOwner {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void CollectResourceFootprint(void* collector);
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void CollectResourceFootprint(void* collector);
};

class ResourceHandle {
public:
    void* target;
    int unk4;
    Stub::ICollectorOwner* GetDword_0x0();
};

class ObjectNodeLightProbeBlueprint {
public:
    int unk0[0x14C / 4];
    ResourceHandle envMapHandle;
    void CollectResourceFootprint(void* collector);
};
}

// FUNCTION: 0x0055F710
void GraphicsStructures::ObjectNodeLightProbeBlueprint::CollectResourceFootprint(void* collector)
{
    ((ObjectNodeBlueprint*)this)->CollectResourceFootprint(collector);
    if (envMapHandle.target != 0) {
        Stub::ICollectorOwner* p = envMapHandle.GetDword_0x0();
        p->CollectResourceFootprint(collector);
    }
}
