#pragma once
// 0x4C bytes. The constructor 0x007DF4A0 builds the core at offset 0,
// then the name at +0x28 and the safe pointer at +0x44.
#include "EC/Cutscene/ActorMember168Core.h"
#include <stddef.h>

namespace EC
{
namespace Cutscene
{
class ActorMember168 : public ActorMember168Core
{
  public:
    ActorMember168(Multithreading::SynchSafePointer<Animation::AnimationTree> a); // 0x007DF4A0
    ~ActorMember168();                                                            // 0x007DF530

    ECBase::ECString name;                                          // +0x28
    Multithreading::SynchSafePointer<Animation::AnimationTree> ptr; // +0x44
};
} // namespace Cutscene
} // namespace EC
typedef char EC__Cutscene__ActorMember168_off_name[offsetof(EC::Cutscene::ActorMember168, name) == 0x28 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168_off_ptr[offsetof(EC::Cutscene::ActorMember168, ptr) == 0x44 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168_size[sizeof(EC::Cutscene::ActorMember168) == 0x4C ? 1 : -1];
