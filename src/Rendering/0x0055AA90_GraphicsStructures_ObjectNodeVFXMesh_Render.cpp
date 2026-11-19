namespace GraphicsStructures {

class ObjectNodeMesh {
public:
    void Render(void* context);
};

class ObjectNodeVFXMesh : public ObjectNodeMesh {
public:
    char pad0[0x50 - sizeof(ObjectNodeMesh)];
    float f50;
    float f54;
    float f58;
    float f5C;

    void Render(void* context);
};

}

namespace GraphicsStructures {

// FUNCTION: 0x0055AA90
void ObjectNodeVFXMesh::Render(void* context)
{
    char* c = (char*)context;
    *(float*)(c + 0xd0) = f50;
    *(float*)(c + 0xd4) = f54;
    *(float*)(c + 0xd8) = f58;
    *(float*)(c + 0xdc) = f5C;
    ObjectNodeMesh::Render(context);
}

}
