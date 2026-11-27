#include "EC/Cutscene/ActorMember168Core.h"

// FUNCTION: 0x007DE460 EC::Cutscene::ActorMember168Core::ActorMember168Core
void EmitActorMember168CoreConstructor(
    EC::Cutscene::ActorMember168Core *value,
    const EC::Cutscene::ActorMember168Core::Compare &compare,
    const EC::Cutscene::ActorMember168Core::EntryList::allocator_type
        &allocator) {
  value->EC::Cutscene::ActorMember168Core::ActorMember168Core(compare,
                                                              allocator);
}

// FUNCTION: 0x007DECB0 EC::Cutscene::ActorMember168Core::~ActorMember168Core
void EmitActorMember168CoreDestructor(EC::Cutscene::ActorMember168Core *value) {
  value->EC::Cutscene::ActorMember168Core::~ActorMember168Core();
}
