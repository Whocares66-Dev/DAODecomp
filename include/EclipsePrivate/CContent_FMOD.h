void __cdecl operator delete(void *) throw();
#pragma once
#include <windows.h>
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
#include <new>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
struct PropArgs;
struct PropArgs
{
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

namespace EclipsePrivate
{
struct ParamInfo
{
    char **name;
    float value;
    float rangeMin;
    float rangeMax;
    float seekSpeed;
    float velocity;
};
} // namespace EclipsePrivate

#include "EclipsePrivate/CContent.h"

namespace EclipsePrivate
{
class CContent_FMOD : public EclipsePrivate::CContent
{
  public:
    virtual ~CContent_FMOD(); // slot 0, 0x005C1220
    virtual bool LoadEvent(const ECBase::ECString *name, unsigned int flag,
                           unsigned char b);                       // override slot 1, matched, 0x005C3390
    virtual bool EnsureEventLoaded();                              // override slot 2, matched, 0x005C1D30
    virtual bool Play(bool startPaused);                           // override slot 3, matched, 0x005BF130
    virtual bool IsPlaying(bool needChannels);                     // override slot 4, matched, 0x005C0590
    virtual bool IsValid();                                        // override slot 5, matched, 0x005C05E0
    virtual bool IsReady();                                        // override slot 6, matched, 0x005BF5D0
    virtual bool FreeEvent();                                      // override slot 7, matched, 0x005BF600
    virtual bool Pause();                                          // override slot 8, matched, 0x005C0820
    virtual bool Resume();                                         // override slot 9, matched, 0x005C0850
    virtual bool SetPlaybackPositionMs(unsigned long long ms);     // override slot 10, matched, 0x005C0660
    virtual bool GetPlaybackPositionMs(unsigned long long *outMs); // override slot 11, matched, 0x005C05F0
    virtual bool GetPositionMs(unsigned int *outMs);               // override slot 12, matched, 0x005C06B0
    virtual bool GetLengthMs(unsigned long long *out,
                             bool flag); // override slot 13, matched, 0x005C1D60
    virtual bool GetInfo(float *audibility, int *numInstances,
                         int *instancesActive); // override slot 14, matched, 0x005C0710
    virtual bool Stop(bool immediate);          // override slot 16, matched, 0x005BF530
    virtual float GetVolume();                  // override slot 17, matched, 0x005BEF80
    virtual float GetPitchOffset();             // override slot 18, matched, 0x005BEF90
    virtual void SetVolume(float volume);       // override slot 19, matched, 0x005BF570
    virtual void SetPitchOffset(float offset);  // override slot 20, matched, 0x005BF580
    virtual void SetOcclusion(float directOcclusion,
                              float reverbOcclusion);                // override slot 22, matched, 0x005C08D0
    virtual void Set3DPanLevel(float level);                         // override slot 24, matched, 0x005C0910
    virtual void Set3DPosition(const float *pos);                    // override slot 25, matched, 0x005C0880
    virtual void Set3DOrientation(const float *forward);             // override slot 26, matched, 0x005BF660
    virtual void Set3DVelocity(const float *v);                      // override slot 27, matched, 0x005BF740
    virtual bool SetCustomRolloffMaxDistance(float maxDistance);     // override slot 28, matched, 0x005C0790
    virtual bool GetParameterInfoByIndex(int index, ParamInfo *out); // override slot 29, matched, 0x005BF7A0
    virtual bool SetParameterByIndex(int index, const void *param);  // override slot 30, matched, 0x005BF820
    virtual bool SetParameter(void *name, float value,
                              bool seek);      // override slot 31, matched, 0x005C3530
    virtual int GetParameterIndex(void *name); // override slot 32, matched, 0x005C35B0
    virtual bool GetProperty(ECBase::ECString *name,
                             void *value);                          // override slot 33, matched, 0x005C1EB0
    virtual bool ApplyReverbInstance();                             // override slot 34, 0x005C1B40
    virtual void SetReverbPresetName(const ECBase::ECString &name); // override slot 35, matched, 0x005BEFE0
    virtual bool GetEventProperties(int *out,
                                    bool flag);                    // override slot 36, matched, 0x005BE8E0
    virtual bool GetGroupName(void *outName);                      // override slot 38, matched, 0x005BF890
    virtual void GetCategoryName(ECBase::ECString &outName) const; // override slot 39, matched, 0x005BF0F0
    virtual bool ApplyVolumeAndPitch();                            // override slot 40, matched, 0x005C3D10
    virtual void SetSoundDefIndex(int index,
                                  const ECBase::ECString &name); // override slot 41, matched, 0x005BEFA0
    virtual void GetSoundDefIndex(int *index,
                                  ECBase::ECString &name); // override slot 42, matched, 0x005BEFC0
    virtual bool IsAmbientVO(ECBase::ECString *param);     // override slot 43, matched, 0x005C32D0
    virtual int GetEvent();                                // override slot 44, matched, 0x005BEFF0
    virtual bool SetEventProperties(const PropArgs *a);
    CContent_FMOD();
    bool SetCallback(bool enable);
    void RemoveCallbackAndStop();
    bool HasEvent(bool anyState);
    bool GetEventFromSystem(int param_1);
    void *GetParameter(void *param);
    ECBase::ECString reverbPresetName; // +0x70 own, 2 files; also: std::wstring
                                       // reverbPresetName (own, 1 files), std::wstring first
                                       // (own, 1 files); overlapped by weaker: float
                                       // directOcclusion +0x80, float reverbOcclusion +0x84
    ECBase::ECString unk8C;            // +0x8C own, 3 files; also: std::wstring wsB (own, 2
                                       // files), std::wstring second (own, 1 files)
    union {
        FMOD::Event *unkA8;
        FMOD::Event *event;
    }; // +0xA8 own, 26 files; also: int unkA8 (own, 6 files), void* unkA8 (own, 2
       // files), FMOD::Event* event (own, 1 files)
    ECBase::ECString soundDefName; // +0xAC own, 2 files; also: std::wstring wsC (own, 2
                                   // files), std::wstring third (own, 1 files)
    union {
        int soundDefIndex;
        int unkC8;
    }; // +0xC8 own, 4 files; also: int unkC8 (own, 2 files)
    unsigned char unkCC; // +0xCC own, 4 files
    unsigned char unkCD; // +0xCD own, 4 files
    char pad_00CE[0x2];  // +0xCE unproven
    float unkD0;         // +0xD0 own, 4 files
    float unkD4;         // +0xD4 own, 6 files
    float unkD8;         // +0xD8 own, 6 files
    int unkDC;           // +0xDC own, 4 files
};
} // namespace EclipsePrivate
