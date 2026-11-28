
// From src/Animation/0x0084C7F0_FacialAnimation_CreateFxActor.cpp
// Candidate for 0x0084C7F0 FacialAnimation::CreateFxActor.

namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int size);
void __cdecl FxFree(void *p, unsigned int size);

class FxActor
{
  public:
    int pad0[0x60a4 / 4];
    __forceinline static void *operator new(unsigned int size)
    {
        return FxAlloc(size);
    }
    static void operator delete(void *p, unsigned int size);
    FxActor();
};
} // namespace Face
} // namespace OC3Ent

namespace FacialAnimation
{
// FUNCTION: 0x0084C7F0
void *__cdecl CreateFxActor(void)
{
    return new OC3Ent::Face::FxActor();
}
} // namespace FacialAnimation

// From src/Animation/0x0084C860_FacialAnimation_CreateFxAnimSet.cpp
// best attempt, score 4 (0 = match), Claude Haiku 5.5: Function body matches: 0
// bytes differ in 0x0084C860 itself (score 4 only from one reference problem).
// Shape: `return new OC3Ent::Face::FxAnimSet();` where FxAnimSet has an inline
// `static void* operator new(unsigned) { return FxAlloc(0x20); }` (cdecl
// FxAlloc in namespace OC3Ent::Face) and a `static void operator
// delete(void*)`; the new-expression gives the EH frame, the null check and the
// ctor call. Remaining diff: the compiler-generated
// __ehhandler$?CreateFxAnimSet@FacialAnimation@1@SAPAXXZ at 0xAC93D4 differs
// (10 bytes, likely the mov/jmp to ehfuncinfo/__CxxFrameHandler3). Tried global
// class FacialAnimation (mangled
// @FacialAnimation@@SA...) and nested namespace
// FacialAnimation::FacialAnimation (mangled @FacialAnimation@1@SA..., matches
// the original name): both leave the same 10-byte handler diff, so the name is
// not the cause; suspect the handler/funcinfo layout or a second EH-related
// detail. Checks used: 6. Candidate for 0x0084C860
// FacialAnimation::CreateFxAnimSet.

namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int size);

class FxAnimSet
{
  public:
    FxAnimSet();
    static void *operator new(unsigned int size)
    {
        return FxAlloc(0x20);
    }
    static void operator delete(void *p);
};
} // namespace Face
} // namespace OC3Ent

namespace FacialAnimation
{
void *__cdecl CreateFxAnimSet(void);
}

// FUNCTION: 0x0084C860
void *__cdecl FacialAnimation::CreateFxAnimSet(void)
{
    return new OC3Ent::Face::FxAnimSet();
}

// From src/Animation/0x0084E7A0_FacialAnimation_CreateFxActorInstance.cpp
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int size);

class FxActorInstance
{
  public:
    int unk0[0x12];
    __forceinline static void *operator new(unsigned int size)
    {
        return FxAlloc(size);
    }
    static void operator delete(void *p, unsigned int size);
    FxActorInstance(void *actor);
};
} // namespace Face
} // namespace OC3Ent

namespace FacialAnimation
{
void *__cdecl CreateFxActorInstance(void *actor);
}

// FUNCTION: 0x0084E7A0
void *__cdecl FacialAnimation::CreateFxActorInstance(void *actor)
{
    return new OC3Ent::Face::FxActorInstance(actor);
}

// The new-expressions' unwind actions call the class operator delete: one
// out-of-line copy in the exe (0x0084C650, a jump to FxFree), passing the
// object's size.
void OC3Ent::Face::FxActor::operator delete(void *p, unsigned int size)
{
    FxFree(p, size);
}

void OC3Ent::Face::FxActorInstance::operator delete(void *p, unsigned int size)
{
    FxFree(p, size);
}

// FxAnimSet's unwind action passes its size, 0x20.
void OC3Ent::Face::FxAnimSet::operator delete(void *p)
{
    FxFree(p, 0x20);
}
