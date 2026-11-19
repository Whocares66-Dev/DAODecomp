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

class ObjectNodeMesh {
public:
    void Render(void* context);
};
}

// FUNCTION: 0x00559D80
void GraphicsStructures::ObjectNodeMesh::Render(void* context)
{
    char* self = (char*)this;
    if (*(unsigned*)(self - 0x28) > 0 && *(int*)(self - 0x2c) != 0) {
        ObjectNode* mesh = (ObjectNode*)(self - 0x180);
        *(char**)((char*)context + 0xe4) = (char*)mesh;
        void** vt = *(void***)this;
        ((void (__thiscall*)(void*))vt[16])(this);
        void** matVt = *(void***)*(void**)(self - 0x30);
        ((void (__thiscall*)(void*, void*, void*, int))matVt[2])(*(void**)(self - 0x30), mesh->GetDrawBatch(), context, *(int*)(self - 0x28));
    }
}
