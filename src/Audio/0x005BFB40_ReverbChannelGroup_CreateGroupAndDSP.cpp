// Candidate for 0x005BFB40 ReverbChannelGroup_CreateGroupAndDSP.
#include <windows.h>

#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

extern FMOD::System* g_fmodSystem;

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk0[7];
};
}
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
        r = g_fmodSystem->createDSPByType(FMOD_DSP_TYPE_SFXREVERB, pdsp);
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

