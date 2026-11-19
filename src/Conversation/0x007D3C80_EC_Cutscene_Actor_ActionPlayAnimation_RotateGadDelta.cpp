#include <xmmintrin.h>

struct Quaternion {
    static void* RotateVector(void* dst, void* quat, void* vec);
};

namespace EC { namespace Cutscene { namespace Actor {
class Actor;

struct ActorPlayer {
    char pad0[0x22c];
    Actor* henchmanActor;
};

class Actor {
public:
    char pad0[0x150];
    ActorPlayer* player;
    float* GetStageLocalOrientation(float* out);
    void* GetExtendedGadOrientation(void* outQuat);
};

class ActionPlayAnimation {
public:
    char pad0[0x10];
    Actor* actor;
    char pad1[0x90 - 0x14];
    __m128 gad;   // 0x90
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    void RotateGadDelta(void* vec);
};
}}}

struct __declspec(align(16)) QuatPair {
    float x[4];
    float y[4];
};

// FUNCTION: 0x007D3C80
void EC::Cutscene::Actor::ActionPlayAnimation::RotateGadDelta(void* vec)
{
    QuatPair b;
    Actor* a = actor;
    if (a->player->henchmanActor == a) {
        void* r = Quaternion::RotateVector(b.y, a->GetStageLocalOrientation(b.x), vec);
        *(__m128*)vec = *(__m128*)r;
    }
    void* r2 = Quaternion::RotateVector(b.x, actor->GetExtendedGadOrientation(b.y), vec);
    *(__m128*)vec = *(__m128*)r2;
}
