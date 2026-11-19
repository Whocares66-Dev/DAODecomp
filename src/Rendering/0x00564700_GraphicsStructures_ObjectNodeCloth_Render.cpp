namespace Graphics {
class MaterialObjectInstance {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8(void* drawBatch, void* context, int value);
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    void* GetDrawBatch();
};

class ObjectNodeCloth {
public:
    void UploadSimulationResults();
    void Render(void* renderContext);
};
}

// FUNCTION: 0x00564700
void GraphicsStructures::ObjectNodeCloth::Render(void* renderContext)
{
    char* self = (char*)this;
    if (self[0x2c4] != 0) {
        reinterpret_cast<ObjectNodeCloth*>(self - 0x180)->UploadSimulationResults();
    }
    if (self[0x2c5] != 0) {
        void** vt = *(void***)this;
        ((void (__thiscall*)(void*))vt[16])(this);
        ObjectNode* node = reinterpret_cast<ObjectNode*>(self - 0x180);
        void** matVt = *(void***)*(void**)(self - 0x30);
        ((void (__thiscall*)(void*, void*, void*, int))matVt[2])(*(void**)(self - 0x30), node->GetDrawBatch(), renderContext, *(int*)(self - 0x28));
    }
}
