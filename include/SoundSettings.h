#pragma once
// SoundSettings: SoundManager's sound options block (SoundManager +0x28, 0x2C bytes). SoundManager::LoadSoundSettings
// 0x005B5F20 fills it from sound_settings.gda, SoundManager::Initialize passes its address to
// CContentRenderer_FMOD::Init 0x005C54B0, which reads the driver flags (+0x9, +0x14, +0x15), the software channel count
// (+0x18), the event channel count (+0x1C), the stream buffer size (+0x20) and the ADPCM and MPEG codec limits (+0x24,
// +0x28); SoundEventInstance::Start 0x005BAC80 copies the whole block. Offsets are relative to the block.
struct SoundSettings
{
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

    float stealthVolumeDb;                // +0x00
    float conversationDistanceScale;      // +0x04
    unsigned char enableAltAudioMode;     // +0x08
    unsigned char usePcm16SoftwareOutput; // +0x09
    char pad0A[2];
    ListenerBalanceSettings listener; // +0x0C
    OutputSettings output;            // +0x14

    // SoundManager::SoundManager 0x005B8DF0 builds it inline; defined after SoundManager (SoundManager.h), whose
    // listener balance constant it reads.
    SoundSettings(const float &decibels);
};
