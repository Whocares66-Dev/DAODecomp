// Candidate for 0x005BFB40 ReverbChannelGroup_CreateGroupAndDSP.
#include <windows.h>

namespace FMOD {
struct ChannelGroup;
struct DSP;
struct DSPConnection;
struct System;

struct ChannelGroup {
    int __stdcall addDSP(DSP* dsp, DSPConnection** conn);
    int __stdcall addGroup(ChannelGroup* group);
};

struct System {
    int __stdcall getMasterChannelGroup(ChannelGroup** out);
    int __stdcall createChannelGroup(const char* name, ChannelGroup** out);
    int __stdcall createDSPByType(int type, DSP** out);
};

struct DSP {
    int __stdcall setBypass(bool bypass);
};
}

extern FMOD::System* g_fmodSystem;

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk0[7];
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
    FMOD::ChannelGroup* group;   // +0
    FMOD::DSP* dsp;              // +4
    std::wstring name;
    FMOD_REVERB_PROPERTIES props24;
    FMOD_REVERB_PROPERTIES propsA0;
    FMOD_REVERB_PROPERTIES props11C;
    float unk198;
    float fadeSeconds;
    int unk1A0;                  // +0x1a0
    bool CreateGroupAndDSP(const char* name, int id, ReverbChannelGroup* parent, bool createDSP);
};

// FUNCTION: 0x005BFB40
bool ReverbChannelGroup::CreateGroupAndDSP(const char* name, int id, ReverbChannelGroup* parent, bool createDSP)
{
    unk1A0 = id;
    if (parent == 0) {
        if (!createDSP) {
            FMOD::ChannelGroup* master;
            int r = g_fmodSystem->getMasterChannelGroup(&master);
            if (r == 0) {
                group = master;
                return true;
            }
            return false;
        }
    }
    int r = g_fmodSystem->createChannelGroup(name, &group);
    if (r != 0)
        return false;
    if (createDSP) {
        // createChannelGroup succeeded, so r is zero.
        FMOD::DSP** pdsp = &dsp + r;
        r = g_fmodSystem->createDSPByType(0x12, pdsp);
        if (r != 0)
            return false;
        group->addDSP(dsp, (FMOD::DSPConnection**)r);
        dsp->setBypass(true);
    }
    if (parent != 0) {
        FMOD::ChannelGroup* p = parent->group;
        if (p != 0) {
            p->addGroup(group);
        } else {
            return false;
        }
    }
    return true;
}

