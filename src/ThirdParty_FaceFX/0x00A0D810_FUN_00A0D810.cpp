// Candidate for 0x0084C7F0 FacialAnimation::CreateFxActor.

namespace OC3Ent {
namespace Face {
void * __cdecl FxAlloc(unsigned int size);

class FxActor {
public:
    int pad0[0x54 / 4];
    __forceinline static void * operator new(unsigned int size) { return FxAlloc(size); }
    static void operator delete(void *p, unsigned int size);
    FxActor();
};
}
}

namespace FacialAnimation {
// FUNCTION: 0x00A0D810
void * __cdecl CreateFxActor(void)
{
    return new OC3Ent::Face::FxActor();
}
}
