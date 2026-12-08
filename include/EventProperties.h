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
    float dopplerScale;
    float panLevel;
    float reverbWetLevel;
    float reverbDryLevel;
    int fadeInMs;
    int fadeOutMs;
    unsigned int positionRandomization;
};
