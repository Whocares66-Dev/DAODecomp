#pragma once
// Drafted by tools/gen_headers.py for EC::Cutscene::ActorMember168: verify and fix; every line is from what matched files prove.
// sizeof 0x4C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Multithreading/SynchSafePointer.h"
#include <string>
#include <stddef.h>

namespace EC {
namespace Cutscene {
class ActorMember168 {
public:
    ActorMember168(Multithreading::SynchSafePointer<int> a);  // 0x007DF4A0
    // ~StringMap();  // 0x007DF530 (signature not declarable here)

    char pad_0000[0x28];  // +0x0 nothing proves a field here
    std::wstring name;  // +0x28
    Multithreading::SynchSafePointer<int> ptr;  // +0x44
};
}
}
typedef char EC__Cutscene__ActorMember168_off_name[offsetof(EC::Cutscene::ActorMember168, name) == 0x28 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168_off_ptr[offsetof(EC::Cutscene::ActorMember168, ptr) == 0x44 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168_size[sizeof(EC::Cutscene::ActorMember168) == 0x4C ? 1 : -1];
