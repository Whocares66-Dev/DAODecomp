namespace GraphicsStructures {

class PhysicsSpriteParticle;

template <class T>
class ObjectNodeEmitterSpriteLinked {
public:
    ObjectNodeEmitterSpriteLinked(void* owner, void* blueprint);
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class ObjectNodeEmitterBlueprint {
public:
    static void* ConstructLinkedPhysicsSpriteNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x005601A0
void* GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructLinkedPhysicsSpriteNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>(owner, blueprint);
}
