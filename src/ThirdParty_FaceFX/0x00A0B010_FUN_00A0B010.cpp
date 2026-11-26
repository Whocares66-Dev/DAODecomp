#include "OC3Ent/Face/FxActor.h"

namespace OC3Ent {
namespace Face {

// Detaches all active actor instances and destroys the actor's owned components.
// FUNCTION: 0x00A0B010
FxActor::~FxActor() {
    FxActorInstanceList::Iterator it = instances.Begin();
    FxActorInstanceList::Iterator end = instances.End();
    for (; it != end; ++it) {
        (*it)->SetActor(0);
    }
}

}
}
