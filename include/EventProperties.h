#pragma once

// The cached block copied by GetEventProperties and SetEventProperties is 0x50
// bytes.
struct EventProperties
{
    const char *name;
    float volume;
    float pitch;
    int priority;
    int maxPlaybacks;
    int is3D;
    int rolloff;
    float minDistance;
    float maxDistance;
    int headRelative;
    float coneInsideAngle;
    float coneOutsideAngle;
    float coneOutsideVolume;
    float panLevel;            // +0x34 FMOD_EVENTPROPERTY_3D_PANLEVEL
    float centerSpeakerVolume; // +0x38 FMOD_EVENTPROPERTY_SPEAKER_C
    float reverbWetLevel;
    float reverbDryLevel;
    int fadeInMs;
    int fadeOutMs;
    unsigned int positionRandomization;
};
