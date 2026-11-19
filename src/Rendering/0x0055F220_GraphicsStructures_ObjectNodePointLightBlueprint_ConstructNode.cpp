namespace GraphicsStructures {

class ObjectNodePointLight {
public:
    ObjectNodePointLight(void* owner, void* blueprint);
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class ObjectNodePointLightBlueprint {
public:
    static void* ConstructNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x0055F220
void* __cdecl GraphicsStructures::ObjectNodePointLightBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodePointLight(owner, blueprint);
}
