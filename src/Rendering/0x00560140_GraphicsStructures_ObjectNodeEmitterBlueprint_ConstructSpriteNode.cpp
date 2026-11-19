namespace GraphicsStructures {

class SpriteParticle;

template <class T>
class ObjectNodeEmitterSprite {
public:
    ObjectNodeEmitterSprite(void* owner, void* blueprint);
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class ObjectNodeEmitterBlueprint {
public:
    static void* ConstructSpriteNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x00560140
void* GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructSpriteNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeEmitterSprite<SpriteParticle>(owner, blueprint);
}
