#include <windows.h>
#include <xmmintrin.h>

namespace std {
struct wstring {
    wstring(const char* text);
    ~wstring();
    wchar_t buf[8];
    int pad[3];
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
};
}

namespace FMOD {
class EventGroup {
public:
    virtual int __stdcall vf00(int index, char** name);
};

class Event {
public:
    int __stdcall setPaused(bool paused);
    int __stdcall getParentGroup(EventGroup** group);
    int __stdcall start();
};
}

extern void* g_fmodEventSystem;
extern bool g_fmodUp;

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    virtual ~CContent_FMOD();
    virtual void LoadEvent();
    virtual bool EnsureEventLoaded();
    virtual bool Play(bool startPaused);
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
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void SetOcclusion(float directOcclusion, float reverbOcclusion);
    virtual void vf5C();
    virtual void Set3DPanLevel(float level);
    virtual void Set3DPosition(const float* pos);
    virtual void Set3DOrientation(const float* ori);
    virtual void Set3DVelocity(const float* v);
    virtual bool SetCustomRolloffMaxDistance(float maxDistance);
    virtual bool GetParameterInfoByIndex(int index, void* out);
    virtual void vf78();
    virtual bool SetParameter(void* name, float value, bool seek);
    virtual int GetParameterIndex(void* name);
    virtual bool GetProperty(std::wstring* name, void* value);
    virtual bool ApplyReverbInstance();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void ApplyVolumeAndPitch();
    bool SetCallback(bool enable);
    int pad0[3];
    float directOcclusion;
    float reverbOcclusion;
    float panLevel;
    int pad1[7];
    int pad2[2];
    Math::Vector4f position;
    Math::Vector4f orientation;
    Math::Vector4f velocity;
    int pad3[0x38 / 4];
    FMOD::Event* unkA8;
    int pad4[7];
    int soundDefIndex;
    unsigned char unkCC;
    unsigned char unkCD;
};
}

// FUNCTION: 0x005BF130
bool EclipsePrivate::CContent_FMOD::Play(bool startPaused)
{
    if (!g_fmodEventSystem) return false;
    if (!g_fmodUp) return false;
    {
        if (unkCD) {
            SetCallback(true);
        } else {
            SetCallback(false);
        }
        ApplyVolumeAndPitch();
        Set3DPosition((const float*)&position);
        Set3DOrientation((const float*)&orientation);
        Set3DVelocity((const float*)&velocity);
        if (startPaused) {
            unkA8->setPaused(true);
        }
        unkCC = 0;
        FMOD::EventGroup* group;
        char* name;
        if (unkA8->getParentGroup(&group) == 0 && group->vf00(0, &name) == 0) {
            std::wstring wname(name);
            ECBase::ECString& s = (ECBase::ECString&)wname;
            if (s == (unsigned short*)L"gui" || s == (unsigned short*)L"music" || s == (unsigned short*)L"master") {
                unkCC = 1;
            }
        }
        if (unkA8->start()) { unkA8 = 0; return false; }
        ApplyReverbInstance(); return true;
    }
}
