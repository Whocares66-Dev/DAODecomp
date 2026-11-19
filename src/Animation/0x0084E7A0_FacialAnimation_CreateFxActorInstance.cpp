namespace OC3Ent {
namespace Face {
void * __cdecl FxAlloc(unsigned int size);

class FxActorInstance {
public:
    int unk0[0x12];
    __forceinline static void * operator new(unsigned int size) { return FxAlloc(size); }
    static void operator delete(void *p, unsigned int size);
    FxActorInstance(void *actor);
};
}
}

class FacialAnimation {
public:
    static void * __cdecl CreateFxActorInstance(void *actor);
};

// FUNCTION: 0x0084E7A0
void * __cdecl FacialAnimation::CreateFxActorInstance(void *actor)
{
    return new OC3Ent::Face::FxActorInstance(actor);
}
