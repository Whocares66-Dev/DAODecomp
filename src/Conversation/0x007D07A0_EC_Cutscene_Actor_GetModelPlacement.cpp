#include <xmmintrin.h>

namespace LookAt {
int __cdecl GetModelEyePlacement(void* cfg, void* model, void* outPos, void* outRot, void* outUp, void* aimInfo);
}

namespace Math {
namespace Vector4f {
void* __cdecl UnitW();
}
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetPosition(void* outPosition);
    void* GetOrientation(void* outQuaternion);
    void* GetLookAt();
    void* GetModelHandle();
    void ReleaseModelHandle();
    void GetModelPlacement(float* position, float* rotation, float* third, bool resetFirst);
};
}
}

// FUNCTION: 0x007D07A0
void EC::Cutscene::Actor::GetModelPlacement(float* position, float* rotation, float* third, bool resetFirst)
{
    if (resetFirst) {
        ReleaseModelHandle();
    }
    void* cfg = GetLookAt();
    char r = (char)LookAt::GetModelEyePlacement(cfg, GetModelHandle(), position, rotation, third, 0);
    if (r == 0) {
        if (position != 0) {
            __declspec(align(16)) float tmp[4];
            float* p = (float*)GetPosition(tmp);
            *(__m128*)position = *(__m128*)p;
        }
        if (rotation != 0) {
            __declspec(align(16)) float tmp[4];
            float* p = (float*)GetOrientation(tmp);
            rotation[0] = p[0];
            rotation[1] = p[1];
            rotation[2] = p[2];
            rotation[3] = p[3];
        }
        if (third != 0) {
            float* p = (float*)Math::Vector4f::UnitW();
            third[0] = p[0];
            third[1] = p[1];
            third[2] = p[2];
            third[3] = p[3];
        }
    }
}
