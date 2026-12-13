#pragma once
#include "EventProperties.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"

namespace EclipsePrivate
{
class CContent;
struct ParamInfo;
} // namespace EclipsePrivate
namespace FMOD
{
class Event;
}
class SoundDuck;
struct Vector3;
class Quaternion;

// One playing (or pending) sound event. Size 0xC8 (operator new in
// SoundManager::PlayOneShot 0x005BC7F0). Offsets from the address library's
// structs.csv; the member types from the constructor 0x005BA240: three strings
// built by the pool string's default constructor (0x004C0D90), the ducks by
// ECDynArray<?>::ECDynArray(unsigned) 0x005D27A0 and the pause categories by
// ECDynArray<ECBase::ECString>::ECDynArray(unsigned) 0x0040D670.
class SoundEventInstance
{
  public:
    bool ApplyEventProperties();                                                         // 0x005B6530
    bool IsPlaying(bool needChannels);                                                   // 0x005B6560
    bool IsValid();                                                                      // 0x005B6580
    unsigned char FreeEvent();                                                           // 0x005B65A0
    unsigned char GetPlaybackPositionMs(unsigned long long *position);                   // 0x005B65C0
    bool GetInfo(float *audibility, int *numInstances, int *instancesActive);            // 0x005B65E0
    unsigned char SetPlaybackPositionMs(unsigned long long ms);                          // 0x005B6600
    bool ApplyVolumeAndPitch();                                                          // 0x005B6630
    bool GetLengthMs(unsigned long long *lengthMs, bool allowPlayback);                  // 0x005B6650
    bool Pause();                                                                        // 0x005B6670
    bool Resume();                                                                       // 0x005B6690
    bool SetParameter(const ECBase::ECString &name, float value, bool seek);             // 0x005B66B0
    int GetParameterIndex(ECBase::ECString *name);                                       // 0x005B66E0
    bool GetProperty(ECBase::ECString *name, void *out);                                 // 0x005B6700
    bool GetParameterInfoByIndex(int index, EclipsePrivate::ParamInfo *info);            // 0x005B6720
    unsigned char SetParameterByIndex(int index, const EclipsePrivate::ParamInfo *info); // 0x005B6740
    bool GetGroupName(ECBase::ECString *out);                                            // 0x005B6760
    void Set3DVelocity(const Math::Vector4f *velocity);                                  // 0x005B6780
    void Set3DPosition(const Math::Vector4f *position);                                  // 0x005B67D0
    void Set3DOrientation(const Math::Vector4f *forward);                                // 0x005B67F0
    void SetOrientationFromQuat(const Quaternion *quat);                                 // 0x005B6810
    // the content's event path, with its file part replaced by the sound
    // definition's name when it has one
    bool GetEventPath(ECBase::ECString *outName);                                                  // 0x005B6860
    void SetPitchOffset(float pitch);                                                              // 0x005B6980
    void SetReverbPresetName(const ECBase::ECString &name);                                        // 0x005B69A0
    bool ApplyReverbInstance();                                                                    // 0x005B69D0
    void GetOcclusion(float *direct, float *reverb);                                               // 0x005B69F0
    void SetOcclusion(float direct, float reverb);                                                 // 0x005B6A10
    FMOD::Event *GetEvent();                                                                       // 0x005B6A40
    bool GetEventProperties(EventProperties *out, bool fromEvent);                                 // 0x005B6A60
    bool SetEventProperties(const EventProperties *block);                                         // 0x005B6AB0
    bool ApplyMaxDistanceScale();                                                                  // 0x005B6AF0
    bool GetCategoryName(ECBase::ECString &outName);                                               // 0x005B6B30
    void SmoothOcclusion(float dt);                                                                // 0x005B6EB0
    void CreateContent();                                                                          // 0x005B90A0
    unsigned char UpdateDucks(float dt);                                                           // 0x005B90E0
    void OnStart();                                                                                // 0x005B9170
    void OnStop();                                                                                 // 0x005B9250
    bool Stop(bool immediate);                                                                     // 0x005B9330
    void SetVolume(float db);                                                                      // 0x005B9450
    bool ParseEventParameters();                                                                   // 0x005B9750
    SoundEventInstance();                                                                          // 0x005BA240
    ~SoundEventInstance();                                                                         // 0x005BA350
    bool Resolve(const std::wstring &path, bool a, bool b, bool c);                                // 0x005BA530
    bool Resolve(const ECBase::ECString &path, bool loadProject, bool precache, bool nonblocking); // 0x005BA530
    bool Start(bool startPaused, bool cutsceneScale);                                              // 0x005BAC80
    void PinProject(bool pin);                                                                     // 0x005BAF30
    // x, y and z of the content's position (or 0, 0, 0) into a 16-aligned result: TestOcclusion 0x005B7220 and
    // UpdatePlaybackLimits 0x005BBFF0 read it back with movaps.
    Math::Vector4f *GetPosition(Math::Vector4f *out); // 0x005B67A0
    static bool __cdecl LessByDistance(SoundEventInstance *a,
                                       SoundEventInstance *b); // 0x005B6180

    unsigned long long lengthMs;                          // +0x00
    float timeSinceStart;                                 // +0x08
    float timeAudible;                                    // +0x0C
    float maxDistance;                                    // +0x10
    int maxPlaybacks;                                     // +0x14
    int is3D;                                             // +0x18
    int headRelative;                                     // +0x1C
    int timeParamIndex;                                   // +0x20
    float occlusionDirectWanted;                          // +0x24
    float occlusionReverbWanted;                          // +0x28
    float occlusionDirectApplied;                         // +0x2C
    float occlusionReverbApplied;                         // +0x30
    float distanceScale;                                  // +0x34
    ECBase::ECString projectName;                         // +0x38
    ECBase::ECString reverbPreset;                        // +0x54
    EclipsePrivate::CContent *content;                    // +0x70
    EventProperties *cachedProperties;                    // +0x74
    ECBase::ECDynArray<SoundDuck *> ducks;                // +0x78
    ECBase::ECDynArray<ECBase::ECString> pauseCategories; // +0x88
    struct MusicTrack
    {
        ECBase::ECString name;
        bool returnToMain;
        float delay;

        MusicTrack() : returnToMain(0), delay(0.0f)
        {
        }
    } musicTrack;                     // +0x98
    unsigned char holdsProject;       // +0xBC
    unsigned char occludable;         // +0xBD
    unsigned char ownedByManager;     // +0xBE
    unsigned char useMaxPlaybacksFix; // +0xBF
    unsigned char notWanted;          // +0xC0
    unsigned char occlusionSnap;      // +0xC1
    char padC2[2];
    float listenerDistance; // +0xC4
};
