// Candidate for 0x005BF9B0 ReverbChannelGroup_Construct.
// The local is FMOD Ex's FMOD_REVERB_PROPERTIES initialised with FMOD_PRESET_OFF.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

struct FMOD_REVERB_PROPERTIES {
    int Instance;
    int Environment;
    float EnvSize;
    float EnvDiffusion;
    int Room;
    int RoomHF;
    int RoomLF;
    float DecayTime;
    float DecayHFRatio;
    float DecayLFRatio;
    int Reflections;
    float ReflectionsDelay;
    float ReflectionsPan[3];
    int Reverb;
    float ReverbDelay;
    float ReverbPan[3];
    float EchoTime;
    float EchoDepth;
    float ModulationTime;
    float ModulationDepth;
    float AirAbsorptionHF;
    float HFReference;
    float LFReference;
    float RoomRolloffFactor;
    float Diffusion;
    float Density;
    unsigned int Flags;
};

class ReverbChannelGroup {
public:
    ReverbChannelGroup();
    int unk0;
    int unk4;
    std::wstring name;
    FMOD_REVERB_PROPERTIES props24;
    FMOD_REVERB_PROPERTIES propsA0;
    FMOD_REVERB_PROPERTIES props11C;
    float unk198;
    float fadeSeconds;
};

// FUNCTION: 0x005BF9B0
ReverbChannelGroup::ReverbChannelGroup()
    : unk198(0.0f)
{
    FMOD_REVERB_PROPERTIES off = { 0, -1, 7.5f, 1.0f, -10000, -10000, 0,
        1.0f, 1.0f, 1.0f, -2602, 0.007f, { 0.0f, 0.0f, 0.0f }, 200,
        0.011f, { 0.0f, 0.0f, 0.0f }, 0.25f, 0.0f, 0.25f, 0.0f,
        -5.0f, 5000.0f, 250.0f, 0.0f, 0.0f, 0.0f, 0x33f };
    unk4 = 0;
    unk0 = 0;
    propsA0 = off;
    fadeSeconds = 0.33f;
    props24 = off;
    props11C = off;
}
