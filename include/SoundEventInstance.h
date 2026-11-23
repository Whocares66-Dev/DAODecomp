#pragma once

namespace EclipsePrivate { class CContent; }

// One playing (or pending) sound event. Size 0xC8 (operator new in SoundManager::PlayOneShot 0x005BC7F0). Offsets from
// the address library's structs.csv; members whose string or container type is not settled yet are kept as bytes at
// their offsets.
class SoundEventInstance {
public:
    bool ApplyReverbInstance();               // 0x005B69D0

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
    char projectName[0x1C];                   // +0x38 string (std::wstring or the pool string: not settled)
    char reverbPreset[0x1C];                  // +0x54 string (not settled)
    EclipsePrivate::CContent* content;        // +0x70
    void* cachedProperties;                   // +0x74
    char ducks[0x10];                         // +0x78 vector of SoundDuck* (std::vector or ECDynArray: not settled)
    char pauseCategories[0x10];               // +0x88 vector of strings (not settled)
    char musicTrack[0x1C];                    // +0x98 string (not settled)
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
