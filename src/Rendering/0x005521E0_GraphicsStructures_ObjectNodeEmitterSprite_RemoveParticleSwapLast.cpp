namespace GraphicsStructures {

class PhysicsSpriteParticle {
public:
    void ReleasePhysicsActor();
    void RebindActorUserData();
    int pad0[0x90 / 4];
};

template<class T>
class Array {
public:
    T* operator[](unsigned int index);
    void SetSize(unsigned int n);
private:
    int unk0;
public:
    int size;
};

template<class T>
class ObjectNodeEmitterSprite {
public:
    static void __stdcall RemoveParticleSwapLast(unsigned int index, void* array);
};

}

// FUNCTION: 0x005521E0
template<>
void __stdcall GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::RemoveParticleSwapLast(unsigned int index, void* array)
{
    GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>* arr =
        (GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>*)array;
    int count = arr->size;
    GraphicsStructures::PhysicsSpriteParticle* p = (*arr)[index];
    p->ReleasePhysicsActor();
    unsigned int last = count - 1;
    if (index != last) {
        GraphicsStructures::PhysicsSpriteParticle* src = (*arr)[last];
        GraphicsStructures::PhysicsSpriteParticle* dst = (*arr)[index];
        *dst = *src;
        GraphicsStructures::PhysicsSpriteParticle* tail = (*arr)[last];
        ((int*)tail)[0x84 / 4] = 0;
        ((int*)tail)[0x80 / 4] = 0;
    }
    p = (*arr)[index];
    p->RebindActorUserData();
    arr->SetSize(last);
}
