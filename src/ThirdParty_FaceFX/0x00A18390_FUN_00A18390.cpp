// Candidate for 0x0084C7F0 FacialAnimation::CreateFxActor.

#include "OC3Ent/Face/FxActor.h"
namespace OC3Ent {
namespace Face {
void * __cdecl FxAlloc(unsigned int size);

}
}

namespace FacialAnimation {
// FUNCTION: 0x00A18390
void * __cdecl CreateFxActor(void)
{
    return new OC3Ent::Face::FxActor();
}
}
