// Candidate for 0x0084C7F0 FacialAnimation::CreateFxAnimGroup.

namespace OC3Ent {
namespace Face {
void * __cdecl FxAlloc(unsigned int size);

class FxAnimGroup {
public:
    int pad0[0x14 / 4];
    __forceinline static void * operator new(unsigned int size) { return FxAlloc(size); }
    static void operator delete(void *p, unsigned int size);
    FxAnimGroup();
};
}
}

namespace FacialAnimation {
// FUNCTION: 0x00A0CFA0
void * __cdecl CreateFxAnimGroup(void)
{
    return new OC3Ent::Face::FxAnimGroup();
}
}
