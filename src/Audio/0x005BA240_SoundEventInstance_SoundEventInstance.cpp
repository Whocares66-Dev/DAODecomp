#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>
// Candidate for 0x005BA240 SoundEventInstance::SoundEventInstance.



class SoundDuck;

struct SoundMusic {
    ECBase::ECString track;
    unsigned char returnToMain;
    float delay;
    SoundMusic() : returnToMain(0), delay(0.0f) {}
};

class SoundEventInstance {
public:
    int unk0;
    int unk4;
    float timeSinceStart;
    float timeAudible;
    float maxDistance;
    int maxPlaybacks;
    int is3D;
    int unk1C;
    int timeParamIndex;
    float occlusionDirectWanted;
    float occlusionReverbWanted;
    float occlusionDirectApplied;
    float occlusionReverbApplied;
    float distanceScale;
    ECBase::ECString projectName;
    ECBase::ECString reverbPreset;
    void* content;
    void* cachedProperties;
    ECBase::ECDynArray<SoundDuck*> ducks;
    ECBase::ECDynArray<ECBase::ECString> pauseCategories;
    SoundMusic music;
    unsigned char holdsProject;
    unsigned char occludable;
    unsigned char ownedByManager;
    unsigned char useMaxPlaybacksFix;
    unsigned char notWanted;
    unsigned char occlusionSnap;
    char pad1[0x2];
    float listenerDistance;

    SoundEventInstance();
    void CreateContent();
};

// FUNCTION: 0x005BA240
SoundEventInstance::SoundEventInstance()
    : timeSinceStart(-1.0f), timeAudible(-1.0f), projectName(), reverbPreset(), content(0),
      ducks(0), pauseCategories(0), music()
{
    maxDistance = listenerDistance = -1.0f;
    ownedByManager = 0;
    holdsProject = 0;
    occlusionDirectWanted = 0.0f;
    occludable = 1;
    occlusionReverbWanted = 0.0f;
    useMaxPlaybacksFix = 0;
    occlusionDirectApplied = 0.0f;
    notWanted = 1;
    occlusionReverbApplied = 0.0f;
    maxPlaybacks = 0;
    is3D = 0;
    distanceScale = 1.0f;
    unk1C = 0;
    timeParamIndex = -1;
    unk0 = 0;
    unk4 = 0;
    cachedProperties = 0;
    occlusionSnap = 1;
    CreateContent();
}
