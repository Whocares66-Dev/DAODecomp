namespace GraphicsStructures {
class ObjectNode {
public:
    void* GetDrawBatch();
};
}

class MaterialObjectRef {
public:
    virtual void Slot0();
    virtual void Slot4();
    virtual void Slot8(void* batch, void* ctx, void* unk);
    bool IsValid() const;
};

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    void Render(void* ctx);
};
}

// FUNCTION: 0x005B2010
void GraphicsStructures::ObjectNodeTerrain::Render(void* ctx)
{
    char* p = (char*)this;
    if (*(int*)(p + 0x2c) == 0)
        return;
    if (!(*(MaterialObjectRef**)(p - 0x30))->IsValid())
        return;
    void** vt = *(void***)(*(MaterialObjectRef**)(p - 0x30));
    typedef void (__thiscall *Slot8Fn)(void* self, void* batch, void* ctx, void* unk);
    ((Slot8Fn)vt[2])(*(MaterialObjectRef**)(p - 0x30), ((ObjectNode*)(p - 0x180))->GetDrawBatch(), ctx, *(void**)(p - 0x28));
}
