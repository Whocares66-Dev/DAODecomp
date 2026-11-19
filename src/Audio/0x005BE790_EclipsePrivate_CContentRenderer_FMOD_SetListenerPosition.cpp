#include <windows.h>
#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}

struct FMODVector3 {
    float x, y, z;
};

extern char g_fmodUp;
extern void* g_fmodEventSystem;

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    int pad0[4];
    Math::Vector4f listenerPosition;
    void SetListenerPosition(const float* position);
};
}

// FUNCTION: 0x005BE790
void EclipsePrivate::CContentRenderer_FMOD::SetListenerPosition(const float* position)
{
    __m128 v = _mm_load_ps(position);
    _mm_store_ps((float*)&this->listenerPosition, v);
    if (g_fmodUp != 0 && g_fmodEventSystem != 0) {
        FMODVector3 p;
        p.x = position[0];
        p.y = position[1];
        p.z = position[2];
        typedef int (__stdcall *Fn)(void*, int, FMODVector3*, int, int, int);
        Fn fn = (Fn)((*(void***)g_fmodEventSystem)[0x84 / 4]);
        fn(g_fmodEventSystem, 0, &p, 0, 0, 0);
    }
}
