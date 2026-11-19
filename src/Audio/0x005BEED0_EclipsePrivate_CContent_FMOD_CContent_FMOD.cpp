#include <xmmintrin.h>

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Math {
union Vector4f {
    __m128 v;
    struct {
        float x, y, z, w;
    };
};
}

namespace EclipsePrivate {
class CContent {
public:
    virtual ~CContent();
    float directOcclusion;
    float reverbOcclusion;
    float panLevel;
    std::wstring eventPath;
    int pad1[2];
    Math::Vector4f position;
    Math::Vector4f orientation;
    Math::Vector4f velocity;
    CContent();
};

class CContent_FMOD : public CContent {
public:
    CContent_FMOD();
    virtual ~CContent_FMOD();
    virtual void LoadEvent();
    virtual bool EnsureEventLoaded();
    virtual void Play();
    virtual void IsPlaying(bool flag);
    virtual void IsValid();
    virtual void IsReady();
    virtual void FreeEvent();
    virtual bool Pause();
    virtual bool Resume();
    virtual void SetPlaybackPositionMs();
    virtual void GetPlaybackPositionMs();
    virtual void GetPositionMs();
    virtual void GetLengthMs();
    virtual bool GetInfo(float* audibility, int* numInstances, int* instancesActive);
    virtual void vf3C();
    virtual bool Stop(bool immediate);
    std::wstring wsA;
    std::wstring wsB;
    int unkA8;
    std::wstring wsC;
    int unkC8;
    unsigned char unkCC;
    unsigned char unkCD;
    char pad3[2];
    float unkD0;
    float unkD4;
    float unkD8;
    int unkDC;
};
}

// FUNCTION: 0x005BEED0
EclipsePrivate::CContent_FMOD::CContent_FMOD()
    : unkA8(0)
{
    unkD0 = 0.0f;
    unkDC = -1;
    unkD4 = 1.0f;
    unkC8 = -1;
    unkCC = 0;
    unkCD = 0;
    unkD8 = 0.0f;
}
