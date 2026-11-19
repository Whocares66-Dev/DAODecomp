namespace Graphics {
class MaterialObjectInstance {
public:
    void RenderPasses(void* batch, void* context, unsigned count, int a, int b);
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    void* GetDrawBatch();
};

class ObjectNodeMeshSub {
public:
    void RenderPasses(void* context, int a, int b);
};
}

// FUNCTION: 0x00559DD0
void GraphicsStructures::ObjectNodeMeshSub::RenderPasses(void* context, int a, int b)
{
    char* base = (char*)this;
    if (*(unsigned*)(base - 0x28) > 0) {
        ObjectNode* self = (ObjectNode*)(base - 0x180);
        *(ObjectNode**)((char*)context + 0xe4) = self;
        ((Graphics::MaterialObjectInstance*)*(void**)(base - 0x30))->RenderPasses(self->GetDrawBatch(), context, *(unsigned*)(base - 0x28), a, b);
    }
}
