#include <new>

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

    static void* operator new(unsigned size, void* p) { return p; }
    static void operator delete(void*, void*) {}
    ObjectNodeVFXMesh(void* owner, void* blueprint);
    void Render(void* context);
    static void* Construct(void* where, void* owner, void* blueprint);
};

}

namespace GraphicsStructures {

// FUNCTION: 0x0057CB80
void* ObjectNodeVFXMesh::Construct(void* where, void* owner, void* blueprint)
{
    return new (where) ObjectNodeVFXMesh(owner, blueprint);
}

}
