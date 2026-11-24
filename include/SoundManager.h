#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SoundProjectMap.h"

namespace EclipsePrivate { class CContentRenderer; }
class SoundEventInstance;

// The sound system singleton. Size 0x2D0 (operator new in SoundManager::Get 0x005B9020); no vftable. Offsets from
// structs.csv and the 41 matched methods; members whose type is not settled are kept as bytes at their offsets.
class SoundManager {
public:
    SoundManager();                                                   // 0x005B8DF0
    ~SoundManager();                                                  // 0x005B8F70
    static SoundManager* Get();                                       // 0x005B9020
    bool SetReverbPreset(const ECBase::ECString& name, float unused, float time);  // 0x005B7790
    bool GetStringByRowId(int tableId, int rowId, int columnId, ECBase::ECString* out);  // 0x005B6BA0 (this unused)
    unsigned int GetMaterialLabelHash(int tableId, int row);           // 0x005B6F60
    void AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column,
                             std::vector<ECBase::ECString>* paths);  // 0x005B8BB0
    bool LookupSoundEventPaths(unsigned int id, std::vector<ECBase::ECString>* paths, unsigned int* key);  // 0x005B8C60
    // The project's content bank property (CContentBank slot 5), or false when the project is not loaded.
    bool GetProjectGroupProperty(const ECBase::ECString& project, ECBase::ECString* group, ECBase::ECString* property,
                                 int* out);  // 0x005B80B0
    // A random entry of the project's sound set `set`, removed from it (and remembered as the set's last pick); when
    // the set has run out it is erased and freed, and -1 returned.
    int PickRandomSoundSetEntry(const ECBase::ECString& project, int set);  // 0x005B8890
    // A new sound set `set` for the project from `entries`, leaving out the set's last pick; false when the project is
    // not loaded or the set exists.
    unsigned char AddSoundSetEntries(const ECBase::ECString& project, int set, ECBase::ECDynArray<int>* entries);  // 0x005B8970

    char listenerPosition[0x10];                                      // +0x00 (Math::Vector4f)
    char unk10[0x18];                                                 // +0x10
    float stealthVolumeDb;                                            // +0x28
    float conversationDistanceScale;                                  // +0x2C
    int maxAmbientVoices;                                             // +0x30
    int unk34;                                                        // +0x34
    float listenerBalance;                                            // +0x38
    unsigned char unk3C;                                              // +0x3C
    unsigned char unk3D;                                              // +0x3D
    char pad3E[2];
    int unk40[5];                                                     // +0x40
    bool initialised;                                                 // +0x54
    unsigned char occlusionEnabled;                                   // +0x55
    unsigned char unk56;                                              // +0x56
    char pad57[1];
    int ambientVoicesPlaying;                                         // +0x58
    int gameMode;                                                     // +0x5C
    int previousGameMode;                                             // +0x60
    bool soundOff;                                                    // +0x64
    bool voiceOff;                                                    // +0x65
    bool musicOff;                                                    // +0x66
    unsigned char unk67;                                              // +0x67
    float soundSlider;                                                // +0x68
    float voiceSlider;                                                // +0x6C
    float musicSlider;                                                // +0x70
    ECBase::ECString listenerReverbPreset;                            // +0x74 (assigned by ECString::operator= 0x004C2AB0)
    EclipsePrivate::CContentRenderer* renderer;                       // +0x90
    SoundProjectMap* projects;                                        // +0x94
    char tableProjects[0x10];                                         // +0x98 vector of string pairs (not settled)
    ECBase::ECDynArray<SoundEventInstance*> liveInstances;            // +0xA8 (its s_default 0x00C323E8)
    char maxPlaybackGroups[0x2C];                                     // +0xB8 map (not settled)
    char emitters[0x10];                                              // +0xE4 vector of SoundEmitter* (not settled)
    char categoryDuckingEvents[0x2C];                                 // +0xF4 map (not settled)
    void* music;                                                      // +0x120 (MusicController*)
    char unk124[0x2D0 - 0x124];                                       // +0x124 (occlusion cache at +0x130, ...)
};
