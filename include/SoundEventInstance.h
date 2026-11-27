#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"

namespace EclipsePrivate { class CContent; }
class SoundDuck;
struct Vector3;

// One playing (or pending) sound event. Size 0xC8 (operator new in SoundManager::PlayOneShot 0x005BC7F0). Offsets from
// the address library's structs.csv; the member types from the constructor 0x005BA240: three strings built by the pool
// string's default constructor (0x004C0D90), the ducks by ECDynArray<?>::ECDynArray(unsigned) 0x005D27A0 and the pause
// categories by ECDynArray<ECBase::ECString>::ECDynArray(unsigned) 0x0040D670.
class SoundEventInstance {
public:
    bool ApplyReverbInstance();               // 0x005B69D0
    bool GetProperty(ECBase::ECString* name, void* out);           // 0x005B6700
    // the content's event path, with its file part replaced by the sound definition's name when it has one
    bool GetEventPath(ECBase::ECString* outName);                  // 0x005B6860
    void SetReverbPresetName(const ECBase::ECString& name);        // 0x005B69A0
    bool GetCategoryName(ECBase::ECString& outName);               // 0x005B6B30
    bool Resolve(const std::wstring& path, bool a, bool b, int c);  // 0x005BA530
    bool Resolve(const ECBase::ECString& path, bool a, bool b, int c);  // 0x005BA530
    void PinProject(bool pin);                                     // 0x005BAF30
    unsigned char SetPlaybackPositionMs(unsigned long long ms);    // 0x005B6600
    bool GetParameterInfoByIndex(int index, void* info);           // 0x005B6720
    unsigned char SetParameterByIndex(int index, const void* info);  // 0x005B6740
    bool Pause();                                                  // 0x005B6670
    bool Resume();                                                 // 0x005B6690
    bool Stop(bool immediate);                                     // 0x005B9330
    SoundEventInstance();                                          // 0x005BA240
    ~SoundEventInstance();                                         // 0x005BA350
    bool IsPlaying(bool arg);                                       // 0x005B6560
    bool IsValid();                                                // 0x005B6580
    void Set3DVelocity(const Math::Vector4f* velocity);            // 0x005B6780
    void Set3DPosition(const Math::Vector4f* position);            // 0x005B67D0
    void Set3DOrientation(const Math::Vector4f* forward);          // 0x005B67F0
    void SetOrientationFromQuat(const float* quatXyzw);            // 0x005B6810
    void SetVolume(float db);                                      // 0x005B9450
    bool Start(int startArg, bool cutsceneScale);                  // 0x005BAC80
    // 0x005B67A0: the position by value (ghidra_fixes: __thiscall, the result pointer pushed; SoundManager::UpdatePlaybackLimits)
    Vector3 GetPosition();
    // 0x005B6180: cdecl (a, b) (ghidra_fixes prototype), the predicate UpdatePlaybackLimits 0x005BBFF0 sorts a group with
    static bool __cdecl LessByDistance(SoundEventInstance* a, SoundEventInstance* b);

    int unk00;                                // +0x00
    int unk04;                                // +0x04
    float timeSinceStart;                     // +0x08
    float timeAudible;                        // +0x0C
    float maxDistance;                        // +0x10
    int maxPlaybacks;                         // +0x14
    int is3D;                                 // +0x18
    int unk1C;                                // +0x1C
    int timeParamIndex;                       // +0x20
    float occlusionDirectWanted;              // +0x24
    float occlusionReverbWanted;              // +0x28
    float occlusionDirectApplied;             // +0x2C
    float occlusionReverbApplied;             // +0x30
    float distanceScale;                      // +0x34
    ECBase::ECString projectName;             // +0x38
    ECBase::ECString reverbPreset;            // +0x54
    EclipsePrivate::CContent* content;        // +0x70
    void* cachedProperties;                   // +0x74
    ECBase::ECDynArray<SoundDuck*> ducks;     // +0x78
    ECBase::ECDynArray<ECBase::ECString> pauseCategories;  // +0x88
    ECBase::ECString musicTrack;              // +0x98
    unsigned char musicReturnToMain;          // +0xB4
    char padB5[3];
    float musicDelay;                         // +0xB8
    unsigned char holdsProject;               // +0xBC
    unsigned char occludable;                 // +0xBD
    unsigned char ownedByManager;             // +0xBE
    unsigned char useMaxPlaybacksFix;         // +0xBF
    unsigned char notWanted;                  // +0xC0
    unsigned char occlusionSnap;              // +0xC1
    char padC2[2];
    float listenerDistance;                   // +0xC4
};
typedef char SoundEventInstance_size_check[sizeof(SoundEventInstance) == 0xC8 ? 1 : -1];
