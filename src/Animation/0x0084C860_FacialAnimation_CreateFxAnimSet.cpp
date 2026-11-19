// best attempt, score 4 (0 = match), Claude Haiku 5.5: Function body matches: 0 bytes differ in 0x0084C860 itself (score 4 only from one reference problem). Shape: `return new OC3Ent::Face::FxAnimSet();` where FxAnimSet has an inline `static void* operator new(unsigned) { return FxAlloc(0x20); }` (cdecl FxAlloc in namespace OC3Ent::Face) and a `static void operator delete(void*)`; the new-expression gives the EH frame, the null check and the ctor call. Remaining diff: the compiler-generated __ehhandler$?CreateFxAnimSet@FacialAnimation@1@SAPAXXZ at 0xAC93D4 differs (10 bytes, likely the mov/jmp to ehfuncinfo/__CxxFrameHandler3). Tried global class FacialAnimation (mangled @FacialAnimation@@SA...) and nested namespace FacialAnimation::FacialAnimation (mangled @FacialAnimation@1@SA..., matches the original name): both leave the same 10-byte handler diff, so the name is not the cause; suspect the handler/funcinfo layout or a second EH-related detail. Checks used: 6.
// Candidate for 0x0084C860 FacialAnimation::CreateFxAnimSet.

namespace OC3Ent {
namespace Face {
void * __cdecl FxAlloc(unsigned int size);

class FxAnimSet {
public:
    FxAnimSet();
    static void * operator new(unsigned int size) { return FxAlloc(0x20); }
    static void operator delete(void *p);
};
}
}

namespace FacialAnimation {
class FacialAnimation {
public:
    static void * __cdecl CreateFxAnimSet(void);
};
}

// FUNCTION: 0x0084C860
void * __cdecl FacialAnimation::FacialAnimation::CreateFxAnimSet(void)
{
    return new OC3Ent::Face::FxAnimSet();
}
