#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace EclipsePrivate { class CContentRenderer; }
class SoundEventInstance;

// The sound system singleton. Size 0x2D0 (operator new in SoundManager::Get 0x005B9020); no vftable. Offsets from
// structs.csv and the 41 matched methods; members whose type is not settled are kept as bytes at their offsets.
class SoundManager {
public:
    SoundManager();                                                   // 0x005B8DF0
    ~SoundManager();                                                  // 0x005B8F70
    static void* Get();                                               // 0x005B9020
    bool SetReverbPreset(const ECBase::ECString& name, float unused, float time);  // 0x005B7790
    bool GetStringByRowId(int tableId, int rowId, int columnId, ECBase::ECString* out);  // 0x005B6BA0 (this unused)
    unsigned int GetMaterialLabelHash(int tableId, int row);           // 0x005B6F60
    void AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column,
                             std::vector<ECBase::ECString>* paths);  // 0x005B8BB0
    bool LookupSoundEventPaths(unsigned int id, std::vector<ECBase::ECString>* paths, unsigned int* key);  // 0x005B8C60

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
    void* projects;                                                   // +0x94 (SoundProjectMap*)
    char tableProjects[0x10];                                         // +0x98 vector of string pairs (not settled)
    ECBase::ECDynArray<SoundEventInstance*> liveInstances;            // +0xA8 (its s_default 0x00C323E8)
    char maxPlaybackGroups[0x2C];                                     // +0xB8 map (not settled)
    char emitters[0x10];                                              // +0xE4 vector of SoundEmitter* (not settled)
    char categoryDuckingEvents[0x2C];                                 // +0xF4 map (not settled)
    void* music;                                                      // +0x120 (MusicController*)
    char unk124[0x2D0 - 0x124];                                       // +0x124 (occlusion cache at +0x130, ...)
};
