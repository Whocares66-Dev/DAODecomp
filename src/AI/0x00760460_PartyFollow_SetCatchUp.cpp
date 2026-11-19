#include <math.h>
#include <xmmintrin.h>

unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

class PartyFollow {
public:
    static void __stdcall SetCatchUp(void* leader, void* follower);
};

struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

// FUNCTION: 0x00760460
void __stdcall PartyFollow::SetCatchUp(void* leader, void* follower)
{
    char* f = (char*)follower;
    int* p = *(int**)(f + 0xc60);
    if (p == 0 || *p == 0) {
        Vec3f d;
        *(__m128*)&d = _mm_sub_ps(*(__m128*)((char*)leader + 0x120), *(__m128*)(f + 0x120));
        float sum = d.y * d.y + d.x * d.x + d.z * d.z;
        float dist = (float)sqrt(sum);
        if (dist > 2.0f) {
            if (IsObjectOnScreen(follower, 0, 0, 0) == 0) {
                float t = (float)((double)dist - 2.0);
                *(float*)(f + 0xb0c) = (float)((double)t / 2.5);
            }
        }
    }
}
