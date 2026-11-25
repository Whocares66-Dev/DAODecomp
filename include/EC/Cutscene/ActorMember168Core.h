#pragma once
// Drafted by tools/gen_headers.py for EC::Cutscene::ActorMember168Core: verify and fix; every line is from what matched files prove.
// sizeof 0x28 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <list>
#include <stddef.h>
class Elem36; class Member10;

namespace EC {
namespace Cutscene {
class ActorMember168Core {
public:
    ActorMember168Core(void* a, void* b);  // 0x007DE460
    ~ActorMember168Core();  // 0x007DECB0

    void* unk0;  // +0x0
    std::list<Elem36> unk4;  // +0x4
    char unk10[16];  // +0x10, type Member10 has no real header yet: bytes
    int unk20;  // +0x20
    int unk24;  // +0x24
};
}
}
typedef char EC__Cutscene__ActorMember168Core_off_unk0[offsetof(EC::Cutscene::ActorMember168Core, unk0) == 0x0 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_off_unk4[offsetof(EC::Cutscene::ActorMember168Core, unk4) == 0x4 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_off_unk10[offsetof(EC::Cutscene::ActorMember168Core, unk10) == 0x10 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_off_unk20[offsetof(EC::Cutscene::ActorMember168Core, unk20) == 0x20 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_off_unk24[offsetof(EC::Cutscene::ActorMember168Core, unk24) == 0x24 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_size[sizeof(EC::Cutscene::ActorMember168Core) == 0x28 ? 1 : -1];
