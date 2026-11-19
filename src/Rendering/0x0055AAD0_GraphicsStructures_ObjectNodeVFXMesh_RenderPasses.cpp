class ObjectNodeMesh {
public:
    void RenderPasses(void* context, int a, int b);
};

class ObjectNodeVFXMesh : public ObjectNodeMesh {
public:
    char pad0[0x50];
    float f50;
    float f54;
    float f58;
    float f5c;
    // FUNCTION: 0x0055AAD0
    void RenderPasses(void* context, int a, int b);
};

void ObjectNodeVFXMesh::RenderPasses(void* context, int a, int b)
{
    char* c = (char*)context;
    *(float*)(c + 0xd0) = f50;
    *(float*)(c + 0xd4) = f54;
    *(float*)(c + 0xd8) = f58;
    *(float*)(c + 0xdc) = f5c;
    ObjectNodeMesh::RenderPasses(context, a, b);
}
