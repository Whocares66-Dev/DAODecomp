#pragma once

#include <xmmintrin.h>

namespace std {
struct wstring {
    wstring();
    wstring& operator=(const wchar_t* s);
    ~wstring();
    int pad0[7];
};
}

namespace Math {
union Vector4f {
    __m128 v;
    Vector4f& operator=(__m128 value) { v = value; return *this; }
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
    virtual bool LoadEvent(const wchar_t* name, int flag, bool wantsCallback);  // new slot 1, matched, 0x005BDE20
    virtual bool EnsureEventLoaded();  /* new slot 2, not yet matched, named after EclipsePrivate::CContent_FMOD::EnsureEventLoaded */
    virtual /*?*/ void Play(/* signature not read: see the disassembly */);  /* new slot 3, not yet matched, named after EclipsePrivate::CContent_FMOD::Play */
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
    virtual /*?*/ void SetEventProperties(/* signature not read: see the disassembly */);  /* new slot 37, not yet matched, named after EclipsePrivate::CContent_FMOD::SetEventProperties */
    virtual bool GetGroupName(void* outName);  /* new slot 38, not yet matched, named after EclipsePrivate::CContent_FMOD::GetGroupName */
    virtual void GetCategoryName(std::wstring& outName) const;  /* new slot 39, not yet matched, named after EclipsePrivate::CContent_FMOD::GetCategoryName */
    virtual /*?*/ void ApplyVolumeAndPitch(/* signature not read: see the disassembly */);  /* new slot 40, not yet matched, named after EclipsePrivate::CContent_FMOD::ApplyVolumeAndPitch */
    virtual void SetSoundDefIndex(int index, const std::wstring& name);  /* new slot 41, not yet matched, named after EclipsePrivate::CContent_FMOD::SetSoundDefIndex */
    virtual void GetSoundDefIndex(int* index, std::wstring& name);  /* new slot 42, not yet matched, named after EclipsePrivate::CContent_FMOD::GetSoundDefIndex */
    virtual bool IsAmbientVO(std::wstring* param);  /* new slot 43, not yet matched, named after EclipsePrivate::CContent_FMOD::IsAmbientVO */
    virtual int GetEvent();  /* new slot 44, not yet matched, named after EclipsePrivate::CContent_FMOD::GetEvent */
    CContent();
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


