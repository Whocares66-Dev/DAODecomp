#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class Audio {
public:
    float DecibelsToGain(float decibels);
};

class SoundManager {
public:
    static Audio* Get();
};

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void SetVolume(float db);
};

// FUNCTION: 0x005B9450
void SoundEventInstance::SetVolume(float db)
{
    if (content != 0) {
        content->SetVolume(SoundManager::Get()->DecibelsToGain(db));
    }
}
