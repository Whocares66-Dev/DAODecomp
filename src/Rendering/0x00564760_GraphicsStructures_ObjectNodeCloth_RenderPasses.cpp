namespace Graphics {
class MaterialObjectInstance {
public:
    void RenderPasses(void* batch);
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    void* GetDrawBatch(int a, unsigned count, int b, int c);
};

class ObjectNodeCloth {
public:
    void RenderPasses(int a, int b, int c);
    void UploadSimulationResults();
};
}

// FUNCTION: 0x00564760
void GraphicsStructures::ObjectNodeCloth::RenderPasses(int a, int b, int c)
{
    char* base = (char*)this;
    if (*(base + 0x2c4) != 0) {
        ((ObjectNodeCloth*)(base - 0x180))->UploadSimulationResults();
    }
    if (*(base + 0x2c5) != 0) {
        ObjectNode* self = (ObjectNode*)(base - 0x180);
        void* batch = self->GetDrawBatch(a, *(unsigned*)(base - 0x28), b, c);
        ((Graphics::MaterialObjectInstance*)*(void**)(base - 0x30))->RenderPasses(batch);
    }
}
