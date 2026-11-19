namespace GraphicsStructures {

class ObjectNodeAmbientLight {
public:
    ObjectNodeAmbientLight(void* owner, void* blueprint);
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class ObjectNodeAmbientLightBlueprint {
public:
    static void* ConstructNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x0055F280
void* __cdecl GraphicsStructures::ObjectNodeAmbientLightBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeAmbientLight(owner, blueprint);
}
