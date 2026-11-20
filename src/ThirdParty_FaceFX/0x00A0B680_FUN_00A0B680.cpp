// Candidate for 0x0084C7F0 FacialAnimation::CreateFxAnimSet.

namespace OC3Ent {
namespace Face {
void * __cdecl FxAlloc(unsigned int size);

class FxAnimSet {
public:
    int pad0[0x20 / 4];
    __forceinline static void * operator new(unsigned int size) { return FxAlloc(size); }
    static void operator delete(void *p, unsigned int size);
    FxAnimSet();
};
}
}

namespace FacialAnimation {
// FUNCTION: 0x00A0B680
void * __cdecl CreateFxAnimSet(void)
{
    return new OC3Ent::Face::FxAnimSet();
}
}
