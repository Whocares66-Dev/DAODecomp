#pragma once
#include <windows.h>
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl operator_delete(void*) throw();
struct StrTemp;
namespace std {
struct string {
    int hdr;
    char buf[16];
    int size;
    int res;
    ~string() throw() { if ((unsigned)res >= 16) operator delete(*(void**)buf); size=0; res=15; buf[0]=0; }
    const char* c_str() const { return (unsigned)res >= 16 ? *(char* const*)buf : buf; }
};
struct wstring {
    int pad[7];
    wstring(); wstring(const char*); ~wstring();
    wstring& operator=(const wstring&); wstring& operator=(const wchar_t*);
    __forceinline const wstring& self() const { return *this; }
    string FUN_004C3AE0();
    StrTemp FUN_004C3AE0() const;
};
}
struct StrTemp {
    int unk0;
    union { wchar_t inl[8]; wchar_t* ptr; } u;
    int size; unsigned cap;
    ~StrTemp() throw() { if (cap >= 0x10) operator_delete(u.ptr); }
};
struct ParameterString {
    ParameterString() {}
    ~ParameterString() throw() { if (res >= 16) ::operator delete(*(void**)buf); }
    char buf[16]; unsigned size; unsigned res;
};
struct PropArgs;
struct FMOD_VECTOR { float x, y, z; };
namespace FMOD { class EventCategory { public: virtual int __stdcall GetName(int, char**); }; class EventGroup; class EventParameter; class EventCategory; struct ChannelGroup; struct EVENT_INFO; }
struct PropArgs {
    int w0;
    float f4;
    float f8;
    float fC;
    int pad10;
    float f14;
    float f18;
    float f1C;
    float f20;
    int f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    int pad38[3];
    int f44;
    int f48;
};

namespace FMOD {
class Event {
public:
    static int __stdcall getNumProperties(Event* ev, int* count);
    static int __stdcall getPropertyByIndex(Event* ev, int index, void* value, bool flag);
static int __stdcall getPropertyByIndex(Event* e, int index, void* value, int flag);
static int __stdcall setPropertyByIndex(Event* e, int index, void* value, int flag);
static int __stdcall stop(Event* e, int flag);
static int __stdcall setCallback(Event* event, void* callback, void* userData);
int __stdcall setPaused(bool paused);
int __stdcall getParentGroup(EventGroup** group);
int __stdcall start();
static int __stdcall stop(Event* event, bool immediate);
static int __stdcall getState(Event* ev, unsigned char* state);
int __stdcall getState(unsigned int* state);
static int __stdcall getParentGroup(Event* ev, void** group);
static void __stdcall set3DAttributes(Event* self, const FMOD_VECTOR* a, const FMOD_VECTOR* b, const FMOD_VECTOR* c);
static void __stdcall set3DAttributes(Event* self, const float* pos, const float* vel, const float* alt);
static int __stdcall getParameterByIndex(Event* e, int index, EventParameter** out);
static int __stdcall getParentGroup(Event* self, EventGroup** out);
static unsigned int __stdcall getState(Event* event, unsigned int* state);
static int __stdcall getChannelGroup(Event* self, void** group);
static int __stdcall getChannelGroup(Event* event, ChannelGroup** group);
static int __stdcall getInfo(Event* event, int* index, char** name, void* info);
int __stdcall getInfo(int* index, char** name, EVENT_INFO* info);
static int __stdcall setPaused(Event* ev, int paused);
static void __stdcall set3DAttributes(void* pos, void* vel, void* alt_pan, void* extra);
static void __stdcall set3DOcclusion(Event* self, float directOcclusion, float reverbOcclusion);
static void __stdcall setPropertyByIndex(Event* self, int index, void* value, bool immediate);
static int __stdcall stop(void* ev, int immediate);
static int __stdcall getChannelGroup(void* ev, void** out);
static int __stdcall start(void* ev);
static int __stdcall setPaused(void* ev, int paused);
static int __stdcall getInfo(void* ev, void* name, void* type, void* info);
static int __stdcall getProperty(void* ev, const char* name, void* value, int flag);
int __stdcall getParameter(const char* name, EventParameter** parameter);
int __stdcall getCategory(EventCategory** out);
static int __stdcall getCategory(Event* ev, EventCategory** out);
static int __stdcall getVolume(Event* e, float* v);
static int __stdcall setVolume(Event* e, float v);
static int __stdcall getPitch(Event* e, float* p, int units);
static int __stdcall setPitch(Event* e, float p, int units);
};
}

namespace FMOD {
class EventGroup {
public:
    virtual int __stdcall vf00(int index, char** name);
};
}



namespace FMOD {
class EventParameter {
public:
    static int __stdcall getInfo(EventParameter* p, int* index, char** name);
    static int __stdcall getRange(EventParameter* p, float* min, float* max);
    static int __stdcall getSeekSpeed(EventParameter* p, float* speed);
    static int __stdcall getValue(EventParameter* p, float* value);
    static int __stdcall getVelocity(EventParameter* p, float* velocity);
static int __stdcall setSeekSpeed(EventParameter* self, float speed);
static int __stdcall setVelocity(EventParameter* self, float velocity);
static int __stdcall setValue(EventParameter* self, float value);
static int __stdcall getInfo(EventParameter* p, void** name, int flags);
};
}

namespace EclipsePrivate {
struct ParamInfo {
    char** name;
    float value;
    float rangeMin;
    float rangeMax;
    float seekSpeed;
    float velocity;
};
}

namespace FMOD {
class EventParameter;
}

namespace FMOD {
class EventGroup;
}

namespace FMOD {
typedef unsigned int FMOD_RESULT;
}

namespace FMOD {
struct ChannelGroup;
}

namespace FMOD {
struct EVENT_INFO {
    int pad0[4];
    int instancesActive;
    int pad1[4];
    float audibility;
    int numInstances;
    int pad2[2];
};
}

namespace Math {
union Vector4f {
    Vector4f& operator=(__m128 value) { *(__m128*)this = value; return *this; }
    struct {
        float x, y, z, w;
    };
};
}

namespace EclipsePrivate {
struct ParamInfo;
class CContent {
public:
    virtual ~CContent();  // slot 0, 0x005BDF10
    virtual bool LoadEvent(const std::wstring* name, unsigned int flag, unsigned char b);  // new slot 1, matched, 0x005BDE20
    virtual bool EnsureEventLoaded();  /* new slot 2, not yet matched, named after EclipsePrivate::CContent_FMOD::EnsureEventLoaded */
    virtual bool Play(bool startPaused);  /* new slot 3, not yet matched, named after EclipsePrivate::CContent_FMOD::Play */
    virtual bool IsPlaying(bool needChannels);  /* new slot 4, not yet matched, named after EclipsePrivate::CContent_FMOD::IsPlaying */
    virtual bool IsValid();  /* new slot 5, not yet matched, named after EclipsePrivate::CContent_FMOD::IsValid */
    virtual bool IsReady();  /* new slot 6, not yet matched, named after EclipsePrivate::CContent_FMOD::IsReady */
    virtual bool FreeEvent();  /* new slot 7, not yet matched, named after EclipsePrivate::CContent_FMOD::FreeEvent */
    virtual bool Pause();  /* new slot 8, not yet matched, named after EclipsePrivate::CContent_FMOD::Pause */
    virtual bool Resume();  /* new slot 9, not yet matched, named after EclipsePrivate::CContent_FMOD::Resume */
    virtual bool SetPlaybackPositionMs(unsigned long long ms);  /* new slot 10, not yet matched, named after EclipsePrivate::CContent_FMOD::SetPlaybackPositionMs */
    virtual bool GetPlaybackPositionMs(unsigned long long* outMs);  /* new slot 11, not yet matched, named after EclipsePrivate::CContent_FMOD::GetPlaybackPositionMs */
    virtual bool GetPositionMs(unsigned int* outMs);  /* new slot 12, not yet matched, named after EclipsePrivate::CContent_FMOD::GetPositionMs */
    virtual bool GetLengthMs(unsigned long long* out, bool flag);  /* new slot 13, not yet matched, named after EclipsePrivate::CContent_FMOD::GetLengthMs */
    virtual bool GetInfo(float* audibility, int* numInstances, int* instancesActive);  /* new slot 14, not yet matched, named after EclipsePrivate::CContent_FMOD::GetInfo */
    virtual void vf3C();  /* new slot 15, not yet matched */
    virtual bool Stop(bool immediate);  /* new slot 16, not yet matched, named after EclipsePrivate::CContent_FMOD::Stop */
    virtual float GetVolume();  /* new slot 17, not yet matched, named after EclipsePrivate::CContent_FMOD::GetVolume */
    virtual float GetPitchOffset();  /* new slot 18, not yet matched, named after EclipsePrivate::CContent_FMOD::GetPitchOffset */
    virtual void SetVolume(float volume);  /* new slot 19, not yet matched, named after EclipsePrivate::CContent_FMOD::SetVolume */
    virtual void SetPitchOffset(float offset);  /* new slot 20, not yet matched, named after EclipsePrivate::CContent_FMOD::SetPitchOffset */
    virtual void GetOcclusion(float* direct, float* reverb);  // new slot 21, matched, 0x005BDE40
    virtual void SetOcclusion(float directOcclusion, float reverbOcclusion);  /* new slot 22, not yet matched, named after EclipsePrivate::CContent_FMOD::SetOcclusion */
    virtual void GetPanLevel(float* panLevel);  // new slot 23, matched, 0x005BDE80
    virtual void Set3DPanLevel(float panLevel);  // new slot 24, matched, 0x005BDE90
    virtual void Set3DPosition(const float* pos);  // new slot 25, matched, 0x005BDEC0
    virtual void Set3DOrientation(const float* forward);  /* new slot 26, not yet matched, named after EclipsePrivate::CContent_FMOD::Set3DOrientation */
    virtual void Set3DVelocity(const float* v);  // new slot 27, matched, 0x005BDEA0
    virtual bool SetCustomRolloffMaxDistance(float maxDistance);  /* new slot 28, not yet matched, named after EclipsePrivate::CContent_FMOD::SetCustomRolloffMaxDistance */
    virtual bool GetParameterInfoByIndex(int index, ParamInfo* out);  /* new slot 29, not yet matched, named after EclipsePrivate::CContent_FMOD::GetParameterInfoByIndex */
    virtual bool SetParameterByIndex(int index, const void* param);  /* new slot 30, not yet matched, named after EclipsePrivate::CContent_FMOD::SetParameterByIndex */
    virtual bool SetParameter(void* name, float value, bool seek);  /* new slot 31, not yet matched, named after EclipsePrivate::CContent_FMOD::SetParameter */
    virtual int GetParameterIndex(void* name);  /* new slot 32, not yet matched, named after EclipsePrivate::CContent_FMOD::GetParameterIndex */
    virtual bool GetProperty(std::wstring* name, void* value);  /* new slot 33, not yet matched, named after EclipsePrivate::CContent_FMOD::GetProperty */
    virtual bool ApplyReverbInstance();  /* new slot 34, not yet matched, named after EclipsePrivate::CContent_FMOD::ApplyReverbInstance */
    virtual void SetReverbPresetName(const std::wstring& name);  /* new slot 35, not yet matched, named after EclipsePrivate::CContent_FMOD::SetReverbPresetName */
    virtual bool GetEventProperties(int* out, bool flag);  /* new slot 36, not yet matched, named after EclipsePrivate::CContent_FMOD::GetEventProperties */
    virtual bool SetEventProperties(const PropArgs* a);  /* new slot 37, not yet matched, named after EclipsePrivate::CContent_FMOD::SetEventProperties */
    virtual bool GetGroupName(void* outName);  /* new slot 38, not yet matched, named after EclipsePrivate::CContent_FMOD::GetGroupName */
    virtual void GetCategoryName(std::wstring& outName) const;  /* new slot 39, not yet matched, named after EclipsePrivate::CContent_FMOD::GetCategoryName */
    virtual bool ApplyVolumeAndPitch();  /* new slot 40, not yet matched, named after EclipsePrivate::CContent_FMOD::ApplyVolumeAndPitch */
    virtual void SetSoundDefIndex(int index, const std::wstring& name);  /* new slot 41, not yet matched, named after EclipsePrivate::CContent_FMOD::SetSoundDefIndex */
    virtual void GetSoundDefIndex(int* index, std::wstring& name);  /* new slot 42, not yet matched, named after EclipsePrivate::CContent_FMOD::GetSoundDefIndex */
    virtual bool IsAmbientVO(std::wstring* param);  /* new slot 43, not yet matched, named after EclipsePrivate::CContent_FMOD::IsAmbientVO */
    virtual int GetEvent();  /* new slot 44, not yet matched, named after EclipsePrivate::CContent_FMOD::GetEvent */
    CContent();
    char pad0[12];
    float directOcclusion;  // +0x10 own, 6 files
    float reverbOcclusion;  // +0x14 own, 6 files
    float panLevel;  // +0x18 own, 7 files
    std::wstring eventPath;  // +0x1C own, 6 files; also: std::wstring unk1C (own, 1 files)
    char pad_0038[0x8];  // +0x38 unproven
    Math::Vector4f position;  // +0x40 own, 3 files; also: __m128 position (own, 1 files), Vector3 position (used, 1 files)
    Math::Vector4f orientation;  // +0x50 own, 3 files
    Math::Vector4f velocity;  // +0x60 own, 3 files; also: __m128 velocity (own, 1 files)
};
}



namespace EclipsePrivate {
class CContent_FMOD : public EclipsePrivate::CContent {
public:
    virtual ~CContent_FMOD();  // slot 0, 0x005C1220
    virtual bool LoadEvent(const std::wstring* name, unsigned int flag, unsigned char b);  // override slot 1, matched, 0x005C3390
    virtual bool EnsureEventLoaded();  // override slot 2, matched, 0x005C1D30
    virtual bool Play(bool startPaused);  // override slot 3, matched, 0x005BF130
    virtual bool IsPlaying(bool needChannels);  // override slot 4, matched, 0x005C0590
    virtual bool IsValid();  // override slot 5, matched, 0x005C05E0
    virtual bool IsReady();  // override slot 6, matched, 0x005BF5D0
    virtual bool FreeEvent();  // override slot 7, matched, 0x005BF600
    virtual bool Pause();  // override slot 8, matched, 0x005C0820
    virtual bool Resume();  // override slot 9, matched, 0x005C0850
    virtual bool SetPlaybackPositionMs(unsigned long long ms);  // override slot 10, matched, 0x005C0660
    virtual bool GetPlaybackPositionMs(unsigned long long* outMs);  // override slot 11, matched, 0x005C05F0
    virtual bool GetPositionMs(unsigned int* outMs);  // override slot 12, matched, 0x005C06B0
    virtual bool GetLengthMs(unsigned long long* out, bool flag);  // override slot 13, matched, 0x005C1D60
    virtual bool GetInfo(float* audibility, int* numInstances, int* instancesActive);  // override slot 14, matched, 0x005C0710
    virtual bool Stop(bool immediate);  // override slot 16, matched, 0x005BF530
    virtual float GetVolume();  // override slot 17, matched, 0x005BEF80
    virtual float GetPitchOffset();  // override slot 18, matched, 0x005BEF90
    virtual void SetVolume(float volume);  // override slot 19, matched, 0x005BF570
    virtual void SetPitchOffset(float offset);  // override slot 20, matched, 0x005BF580
    virtual void SetOcclusion(float directOcclusion, float reverbOcclusion);  // override slot 22, matched, 0x005C08D0
    virtual void Set3DPanLevel(float level);  // override slot 24, matched, 0x005C0910
    virtual void Set3DPosition(const float* pos);  // override slot 25, matched, 0x005C0880
    virtual void Set3DOrientation(const float* forward);  // override slot 26, matched, 0x005BF660
    virtual void Set3DVelocity(const float* v);  // override slot 27, matched, 0x005BF740
    virtual bool SetCustomRolloffMaxDistance(float maxDistance);  // override slot 28, matched, 0x005C0790
    virtual bool GetParameterInfoByIndex(int index, ParamInfo* out);  // override slot 29, matched, 0x005BF7A0
    virtual bool SetParameterByIndex(int index, const void* param);  // override slot 30, matched, 0x005BF820
    virtual bool SetParameter(void* name, float value, bool seek);  // override slot 31, matched, 0x005C3530
    virtual int GetParameterIndex(void* name);  // override slot 32, matched, 0x005C35B0
    virtual bool GetProperty(std::wstring* name, void* value);  // override slot 33, matched, 0x005C1EB0
    virtual bool ApplyReverbInstance();  /* override slot 34, not yet matched */
    virtual void SetReverbPresetName(const std::wstring& name);  // override slot 35, matched, 0x005BEFE0
    virtual bool GetEventProperties(int* out, bool flag);  // override slot 36, matched, 0x005BE8E0
    virtual bool GetGroupName(void* outName);  // override slot 38, matched, 0x005BF890
    virtual void GetCategoryName(std::wstring& outName) const;  // override slot 39, matched, 0x005BF0F0
    virtual bool ApplyVolumeAndPitch();  // override slot 40, matched, 0x005C3D10
    virtual void SetSoundDefIndex(int index, const std::wstring& name);  // override slot 41, matched, 0x005BEFA0
    virtual void GetSoundDefIndex(int* index, std::wstring& name);  // override slot 42, matched, 0x005BEFC0
    virtual bool IsAmbientVO(std::wstring* param);  // override slot 43, matched, 0x005C32D0
    virtual int GetEvent();  // override slot 44, matched, 0x005BEFF0
    virtual bool SetEventProperties(const PropArgs* a);
    CContent_FMOD();
    bool SetCallback(bool enable);
    void RemoveCallbackAndStop();
    bool HasEvent(bool anyState);
    bool GetEventFromSystem(int param_1);
    void* GetParameter(void* param);
    std::wstring reverbPresetName;  // +0x70 own, 2 files; also: std::wstring reverbPresetName (own, 1 files), std::wstring first (own, 1 files); overlapped by weaker: float directOcclusion +0x80, float reverbOcclusion +0x84
    std::wstring unk8C;  // +0x8C own, 3 files; also: std::wstring wsB (own, 2 files), std::wstring second (own, 1 files)
    union { FMOD::Event* unkA8; FMOD::Event* event; };  // +0xA8 own, 26 files; also: int unkA8 (own, 6 files), void* unkA8 (own, 2 files), FMOD::Event* event (own, 1 files)
    std::wstring soundDefName;  // +0xAC own, 2 files; also: std::wstring wsC (own, 2 files), std::wstring third (own, 1 files)
    union { int soundDefIndex; int unkC8; };  // +0xC8 own, 4 files; also: int unkC8 (own, 2 files)
    unsigned char unkCC;  // +0xCC own, 4 files
    unsigned char unkCD;  // +0xCD own, 4 files
    char pad_00CE[0x2];  // +0xCE unproven
    float unkD0;  // +0xD0 own, 4 files
    float unkD4;  // +0xD4 own, 6 files
    float unkD8;  // +0xD8 own, 6 files
    int unkDC;  // +0xDC own, 4 files
};
}



