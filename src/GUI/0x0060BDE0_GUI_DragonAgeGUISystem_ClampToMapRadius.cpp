#include <math.h>
#include <xmmintrin.h>

class CCArea { public: int pad0[0x574/4]; float minimapScale; };

class CClientExoApp {
public:
    CCArea* GetControlledCreatureArea();
};

extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vec4f {
    float f[4];
    __forceinline Vec4f& operator-=(const Vec4f& other) { _mm_store_ps(f, _mm_sub_ps(_mm_load_ps(f), _mm_load_ps(other.f))); return *this; }
};

namespace GUI {
class DragonAgeGUISystem {
public:
    float* ClampToMapRadius(float* out, float x, float y, float cx, float cy, float radius, bool* inside);
};
}

// FUNCTION: 0x0060BDE0
float* GUI::DragonAgeGUISystem::ClampToMapRadius(float* out, float x, float y, float cx, float cy, float radius, bool* inside)
{
    float local_34 = x;
    float local_38 = y;
    float local_3c = 0.0f;
    bool bVar3 = true;
    if (radius > local_3c) {
        Vec4f a;
        Vec4f b;
        a.f[0] = x;
        a.f[1] = y;
        a.f[2] = local_3c;
        b.f[0] = cx;
        b.f[1] = cy;
        b.f[2] = 0.0f;
        CCArea* areaRaw = g_clientExoApp->GetControlledCreatureArea();
        a -= b;
        *(__m128*)&b = *(__m128*)&a;
        float dx = b.f[0];
        float dy = b.f[1];
        CCArea* area = areaRaw;
        float d2 = (dx * dx + dy * dy) + b.f[2] * b.f[2];
        float dist = (float)sqrt((double)d2);
        dist = dist * area->minimapScale;
        if (dist < radius + 5.0) {
            bVar3 = true;
        } else {
            bVar3 = false;
            local_34 = ((x - cx) / dist) * radius + cx;
            local_38 = ((y - cy) / dist) * radius + cy;
            float fy = y - cy;
            float fx = x - cx;
            float ang = (float)atan2((double)fy, (double)fx);
            float m = (float)(ang * 57.29577791868205);
            local_3c = (float)(m + 90.0);
        }
    }
    *inside = bVar3;
    out[0] = local_34;
    out[1] = local_38;
    out[2] = local_3c;
    return out;
}
