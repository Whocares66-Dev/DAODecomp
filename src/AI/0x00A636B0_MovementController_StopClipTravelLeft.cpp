// Candidate for 0x00A636B0 MovementController::StopClipTravelLeft.

// Supply the omitted static Distance declaration while retaining the shared layouts.
// Static members add no storage; the macro is confined to this header inclusion.
#define w w; static float __cdecl Distance(void*, void*)
#include "MovementAnimController.h"  // verified class header (tools/adopt.py)
#undef w

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    char pad2[0xe0 - 0x75];
    float speed;
    char pad3[0xf0 - 0xe4];
    int state;
    float StopClipTravelLeft();
};

// FUNCTION: 0x00A636B0
float MovementController::StopClipTravelLeft()
{
    float result = 0.0f;
    if (visible && speed > result) {
        MovementAnimController* anim = animationController;
        AnimBase* base = anim->data.animBase;
        if (base != 0) {
            int timeMs = 0;
            int id = anim->GetTransitionClipId(0);
            AnimClip* clip = 0;
            if (id != 0) {
                clip = base->GetNodeById(id);
            } else if (state == 3) {
                clip = reinterpret_cast<AnimClip*>(base->transition);
                timeMs = *reinterpret_cast<int*>(&base->root.pad38[4]);
            }
            if (clip != 0) {
                __declspec(align(16)) Vector3 v = { 0.0f, 0.0f, 0.0f };
                if (clip->GetGobTranslation(timeMs, &v)) {
                    result = Math::Vector4f::Distance(&v, &clip->endTranslation);
                }
            }
        }
    }
    return result;
}
