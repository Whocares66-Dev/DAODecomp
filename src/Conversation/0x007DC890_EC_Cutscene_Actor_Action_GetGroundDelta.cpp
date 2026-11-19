#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

struct Quaternion {
    static void* RotateVector(void* out, void* q, void* v);
};

struct CutscenePlayer {
    int pad0[0xA0 / 4];
    Vec4 stagePosition;
    Vec4 stageOrientation;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetStagePlacePosition(void* out, void* placeTag);
    bool SnapToWalkmesh(float* position);

    class Action {
    public:
        int pad0;
        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        unsigned short pad0E;
        Actor* actor;
        float GetGroundDelta(void* placePosition);
    };

    int pad0[0x150 / 4];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007DC890
float EC::Cutscene::Actor::Action::GetGroundDelta(void* placePosition)
{
    Vec4* sp = &actor->player->stagePosition;
    Vec4 place;
    Vec4 rot;
    void* pp = actor->GetStagePlacePosition(&place, placePosition);
    Vec4* r = (Vec4*)Quaternion::RotateVector(&rot, &actor->player->stageOrientation, pp);
    *(__m128*)&place = _mm_add_ps(*(__m128*)r, *(__m128*)sp);
    rot.x = place.x;
    rot.y = place.y;
    rot.z = place.z;
    if (actor->SnapToWalkmesh(&rot.x)) {
        return rot.z - place.z;
    }
    return 0.0f;
}
