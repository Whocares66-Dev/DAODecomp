namespace GraphicsStructures {

struct SpriteParticle;

template <class T>
class ObjectNodeEmitterSpriteLinked {
public:
    ObjectNodeEmitterSpriteLinked(void* owner, void* blueprint);
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class ObjectNodeEmitterBlueprint {
public:
    static void* ConstructLinkedSpriteNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x005600E0
void* GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructLinkedSpriteNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeEmitterSpriteLinked<SpriteParticle>(owner, blueprint);
}
