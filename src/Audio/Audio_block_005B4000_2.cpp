#include <xmmintrin.h>
#include "Math/Vector3.h"

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}



class SoundManager {
public:
    Math::Vector4f listenerPosition;
    char pad0[0x38 - 0x10];
    float listenerBalance;

    bool SetListenerPosition(float* camera, float* player);
};

static __forceinline __m128 AddV(const __m128& a, const __m128& b) { return _mm_add_ps(a, b); }

struct EventProperties {
    int v[0x14];
};

class SoundEventInstance {
public:
    char pad0[0x74];
    EventProperties* cachedProperties;
    bool ApplyEventProperties();
    bool SetEventProperties(EventProperties* block);
};

class MusicThemeWrapper {
public:
    void Restart();
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    void RestartTheme();
};

// From src/Audio/0x005B6390_SoundManager_SetListenerPosition.cpp
// FUNCTION: 0x005B6390
bool SoundManager::SetListenerPosition(float* camera, float* player)
{
    float cx = camera[0];
    Math::Vector4f pos;
    pos.x = cx;
    pos.y = camera[1];
    pos.z = camera[2];
    bool result = false;
    if (player != 0) {
        float b = listenerBalance;
        __m128 pv = *(__m128*)player;
        __m128 d = _mm_sub_ps(*(__m128*)camera, pv);
        Math::Vector4f s;
        Math::Vector4f dd;
        _mm_store_ps(&dd.x, d);
        s.x = dd.x * b;
        s.y = dd.y * b;
        s.z = dd.z * b;
        _mm_store_ps(&pos.x, AddV(*(__m128*)player, *(__m128*)&s));
    }
    if (Vector3::NotEquals((const Vector3*)&pos, (const Vector3*)this)) {
        _mm_store_ps(&listenerPosition.x, _mm_load_ps(&pos.x));
        result = true;
    }
    return result;
}

// From src/Audio/0x005B6AB0_SoundEventInstance_SetEventProperties.cpp
// FUNCTION: 0x005B6AB0
bool SoundEventInstance::SetEventProperties(EventProperties* block)
{
    if (block)
    {
        if (cachedProperties == 0)
            cachedProperties = (EventProperties*)::operator new(0x50);
        *cachedProperties = *block;
        return ApplyEventProperties();
    }
    return false;
}

// From src/Audio/0x005B7070_MusicController_RestartTheme.cpp
// FUNCTION: 0x005B7070
void MusicController::RestartTheme()
{
    if (this->theme != 0)
    {
        this->theme->Restart();
    }
}
