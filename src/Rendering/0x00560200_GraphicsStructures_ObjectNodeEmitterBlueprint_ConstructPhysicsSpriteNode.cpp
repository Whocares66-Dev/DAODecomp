inline void* __cdecl operator new(unsigned int, void* p) { return p; }
inline void __cdecl operator delete(void*, void*) {}

namespace GraphicsStructures {

class PhysicsSpriteParticle;

template <class T>
class ObjectNodeEmitterSprite {
public:
    ObjectNodeEmitterSprite(void* owner, void* blueprint);
};

class ObjectNodeEmitterBlueprint {
public:
    static void* ConstructPhysicsSpriteNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x00560200
void* __cdecl GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructPhysicsSpriteNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeEmitterSprite<PhysicsSpriteParticle>(owner, blueprint);
}
