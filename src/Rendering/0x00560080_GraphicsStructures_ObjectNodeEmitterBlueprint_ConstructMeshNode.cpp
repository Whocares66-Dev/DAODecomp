namespace GraphicsStructures {

class MeshParticle;

template <class T>
class ObjectNodeEmitterMesh {
public:
    ObjectNodeEmitterMesh(void* owner, void* blueprint);
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class ObjectNodeEmitterBlueprint {
public:
    static void* ConstructMeshNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x00560080
void* GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructMeshNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeEmitterMesh<MeshParticle>(owner, blueprint);
}
