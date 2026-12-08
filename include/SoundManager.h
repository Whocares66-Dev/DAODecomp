#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SoundProjectMap.h"
#include "SoundOcclusionCache.h"
#include "Math/Vector4f.h"

#include <utility>
namespace FMOD { class Event; }

namespace EclipsePrivate
{
class CContentRenderer;
}
class SoundEventInstance;
class SoundEmitter;
class MusicController;
class SoundPlayParams;
namespace Math
{
class Vector4f;
}
struct SoundOptions
{
    bool soundOff;
    bool voiceOff;
    bool musicOff;
    unsigned char unk03;
    float soundSlider;
    float voiceSlider;
    float musicSlider;
};

// A category's ducking event, by category name in
// SoundManager::categoryDuckingEvents: the event's instance and how many
// playing instances of that category hold it (LoadCategoryDuckingEvents
// 0x005BCF60 builds them; SoundEventInstance::Stop 0x005B9330 counts down +4;
// UpdateDucking 0x005BD48C tests the count).
struct CategoryDuckingEvent
{
    SoundEventInstance *instance; // +0x00
    int count;                    // +0x04
    CategoryDuckingEvent() : instance(0), count(0)
    {
    }
};

// The sound system singleton. Size 0x2D0 (operator new in SoundManager::Get
// 0x005B9020); no vftable. Offsets from structs.csv and the 41 matched methods;
// members whose type is not settled are kept as bytes at their offsets.
class SoundManager
{
  public:
    SoundManager();  // 0x005B8DF0
    ~SoundManager(); // 0x005B8F70
    static SoundManager *s_instance;
    static const float s_stealthDuckingDecibels;
    static const float s_listenerBalance;
    static SoundManager *Get(); // 0x005B9020
    bool SetReverbPreset(const ECBase::ECString &name, float unused,
                         float time); // 0x005B7790
    bool GetStringByRowId(int tableId, int rowId, int columnId,
                          ECBase::ECString *out);            // 0x005B6BA0 (this unused)
    unsigned int GetMaterialLabelHash(int tableId, int row); // 0x005B6F60
    void AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column,
                             ECBase::ECDynArray<ECBase::ECString> *paths); // 0x005B8BB0
    bool LookupSoundEventPaths(unsigned int id, std::vector<ECBase::ECString> *paths,
                               const unsigned int *key); // 0x005B8C60
    // The project's content bank property (CContentBank slot 5), or false when
    // the project is not loaded.
    bool GetProjectGroupProperty(const ECBase::ECString &project, ECBase::ECString *group, ECBase::ECString *property,
                                 int *out); // 0x005B80B0
    // A random entry of the project's sound set `set`, removed from it (and
    // remembered as the set's last pick); when the set has run out it is erased
    // and freed, and -1 returned.
    int PickRandomSoundSetEntry(const ECBase::ECString &project,
                                int set); // 0x005B8890
    // A new sound set `set` for the project from `entries`, leaving out the set's
    // last pick; false when the project is not loaded or the set exists. stops
    // every live instance playing the event at the path
    void StopByPath(ECBase::ECString *path); // 0x005BA100
    bool PlayOneShot(const ECBase::ECString *path, Math::Vector4f *position, bool loadProject,
                     SoundPlayParams *params); // 0x005BC7F0
    unsigned char AddSoundSetEntries(const ECBase::ECString &project, int set,
                                     ECBase::ECDynArray<int> *entries); // 0x005B8970

    // the rest of the class's members, with the signatures of their own (matched)
    // files
    Math::Vector4f *GetListenerPosition(Math::Vector4f *out); // 0x005B5E70
    bool GetCPUUsage(float *dsp, float *stream, float *update,
                     float *total);                  // 0x005B5EA0
    void GetMemoryStats(int *current, int *maximum); // 0x005B5EC0
    unsigned char StopEvent(FMOD::Event *event);            // 0x005B5F00
    bool LoadSoundSettings();                        // 0x005B5F20
    bool GetSpeakerModeName(ECBase::ECString *name); // 0x005B60D0
    void *GetOutputHandle();                         // 0x005B60F0
    float VolumeSliderToDecibels(float slider);      // 0x005B61B0
    float DecibelsToGain(float decibels);            // 0x005B6110
    bool SetCategory(ECBase::ECString *name, float *gain, float *volume,
                     float *pitch);                         // 0x005B6210
    bool SetListenerPosition(const Math::Vector4f *camera, const Math::Vector4f *player); // 0x005B6390
    bool FlushListenerPosition();                           // 0x005B6440
    void SetListenerOrientation(const float *forward,
                                const float *up);     // 0x005B64A0
    void SetListenerOrientationFromQuat(float *quat); // 0x005B64C0
    bool GetProjectEventNames(const ECBase::ECString &project,
                              ECBase::ECDynArray<ECBase::ECString> *names); // 0x005B6B60
    void SetReverbPresets(ECBase::ECDynArray<ECBase::ECString> *names);                                     // 0x005B6B80
    bool SetMusicIntensity(float state, float delay);                       // 0x005B6E80
    void TestOcclusion(SoundEventInstance *instance, bool atStart);         // 0x005B7220
    // pauses or resumes the live instances of the category when it is ambient or
    // voice-over, then the renderer's
    bool SetCategoryPaused(const ECBase::ECString &categoryName,
                           bool paused);                           // 0x005B7540 (callers pass literals)
    void UnregisterInstance(SoundEventInstance *instance);         // 0x005B7AC0
    unsigned char UnloadProject(ECBase::ECString *name, unsigned char force);  // 0x005B8630
    void StopAllEmitters();                                        // 0x005BA090
    unsigned char LoadProject(ECBase::ECString *name, unsigned char precache); // 0x005BA220
    bool SyncProjects();                                           // 0x005BB040
    bool EventExists(ECBase::ECString *name);                                  // 0x005BBBD0
    void Shutdown();                                               // 0x005BBF60
    void UpdatePlaybackLimits();                                   // 0x005BBFF0
    void ApplyVolumeOptions(const SoundOptions *options);          // 0x005BC2F0
    bool PlayOnEmitter(ECBase::ECString *path, SoundEmitter *emitter, SoundPlayParams *params);   // 0x005BC940
    bool PlayWeaponHitSound(int soundMatType, int surfaceMaterial,
                            Math::Vector4f *position); // 0x005BCAB0
    void LoadCategoryDuckingEvents();                  // 0x005BCF60
    void UpdateDucking(float dt);                      // 0x005BD220
    bool Initialize(bool a, bool b, void *c);          // 0x005BD660
    void Update(int mode, float dt);                   // 0x005BD880

    Math::Vector4f listenerPosition; // +0x00
    struct DuckingSettings
    {
        int musicDuckCount, sfxDuckCount, musicDuckScale;
        int voiceDuckCount, ambientDuckCount, voiceDuckScale;
    } ducking; // +0x10
    struct ListenerBalanceSettings
    {
        int maxAmbientVoices;
        float listenerBalance;
    };
    struct OutputSettings
    {
        unsigned char limitSurroundTo51;
        unsigned char forceStereo;
        int softwareChannels;
        int maxEventChannels;
        int streamBufferBytes;
        int maxAdpcmCodecs;
        int maxMpegCodecs;
    };
    // Start snapshots this block at +0x28 before updating playback state.
    struct SoundSettings
    {
        float stealthVolumeDb;                // +0x28
        float conversationDistanceScale;      // +0x2C
        unsigned char enableAltAudioMode;     // +0x30
        unsigned char usePcm16SoftwareOutput; // +0x31
        char pad32[2];
        ListenerBalanceSettings listener; // +0x34
        OutputSettings output;            // +0x3C

        __forceinline SoundSettings(DuckingSettings &ducking, const float &decibels)
        {
            double volume = decibels;
            static_cast<volatile int &>(ducking.musicDuckCount) = 0;
            static_cast<volatile int &>(ducking.sfxDuckCount) = 0;
            static_cast<volatile int &>(ducking.musicDuckScale) = 1;
            static_cast<volatile int &>(ducking.voiceDuckCount) = 0;
            static_cast<volatile int &>(ducking.ambientDuckCount) = 0;
            static_cast<volatile int &>(ducking.voiceDuckScale) = 1;
            static_cast<volatile float &>(stealthVolumeDb) = static_cast<float>(volume);

            double scale = 1.8f;
            static_cast<volatile unsigned char &>(enableAltAudioMode) = 0;
            static_cast<volatile float &>(conversationDistanceScale) = static_cast<float>(scale);
            static_cast<volatile unsigned char &>(usePcm16SoftwareOutput) = 0;

            double balance = s_listenerBalance;
            static_cast<volatile int &>(listener.maxAmbientVoices) = 6;
            static_cast<volatile float &>(listener.listenerBalance) = static_cast<float>(balance);
            output.limitSurroundTo51 = 1;
            output.forceStereo = 0;
            output.softwareChannels = 0x40;
            output.maxEventChannels = 0x180;
            output.streamBufferBytes = -1;
            output.maxAdpcmCodecs = 0x3c;
            output.maxMpegCodecs = 0xc;
        }
    } settings;                          // +0x28
    bool initialised;                    // +0x54
    unsigned char occlusionEnabled;      // +0x55
    unsigned char allowMusicProjectLoad; // +0x56
    char pad57[1];
    int ambientVoicesPlaying;                   // +0x58
    int gameMode;                               // +0x5C
    int previousGameMode;                       // +0x60
    bool soundOff;                              // +0x64
    bool voiceOff;                              // +0x65
    bool musicOff;                              // +0x66
    unsigned char unk67;                        // +0x67
    float soundSlider;                          // +0x68
    float voiceSlider;                          // +0x6C
    float musicSlider;                          // +0x70
    ECBase::ECString listenerReverbPreset;      // +0x74 (assigned by
                                                // ECString::operator= 0x004C2AB0)
    EclipsePrivate::CContentRenderer *renderer; // +0x90
    SoundProjectMap *projects;                  // +0x94
    // +0x98: the string-table projects, 0x38-byte (two string) records
    // (constructor 0x005B8820 at 0x005B8EB6)
    ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> > tableProjects;
    ECBase::ECDynArray<SoundEventInstance *> liveInstances; // +0xA8 (its s_default 0x00C323E8)
    // +0xB8: the playing instances of each event with UseMaxPlaybacksFix, by
    // event path (Start's find and insert)
    WStringMap<ECBase::ECDynArray<SoundEventInstance *> *> maxPlaybackGroups;
    ECBase::ECDynArray<SoundEmitter *> emitters;              // +0xE4 (its s_default; SoundEmitter::AttachInstance)
    WStringMap<CategoryDuckingEvent *> categoryDuckingEvents; // +0xF4
    MusicController *music;                                   // +0x120
    char unk124[0x130 - 0x124];                               // +0x124
    SoundOcclusionCache occlusionCache;                       // +0x130 (SoundOcclusionCache, constructor 0x00A2C5A0)
};
typedef char SoundManager_size_check[sizeof(SoundManager) == 0x2D0 ? 1 : -1];
typedef char SoundSettings_size_check[sizeof(SoundManager::SoundSettings) == 0x2C ? 1 : -1];
