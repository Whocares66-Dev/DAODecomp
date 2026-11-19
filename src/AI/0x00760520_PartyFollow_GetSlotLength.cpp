#include <math.h>
#include <xmmintrin.h>

class PartyFollow {
public:
    float GetSlotLength(int slot);
    float slotLength[11];
    int pad0[(0xc18 - 11 * 4) / 4];
    static float s_walkFormation[11][4];
};

struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

// FUNCTION: 0x00760520
float PartyFollow::GetSlotLength(int slot)
{
    float result = 5.0f;
    if (slot < 11) {
        float* p = s_walkFormation[slot];
        Vec3f pos;
        pos.x = p[0];
        pos.y = p[1];
        pos.z = p[2];
        Vec3f zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        Vec3f d;
        *(__m128*)&d = _mm_sub_ps(*(__m128*)&zero, *(__m128*)&pos);
        float sum = d.x * d.x + d.y * d.y + zero.z * zero.z;
        float len = (float)sqrt(sum);
        result = len;
    }
    return result;
}
