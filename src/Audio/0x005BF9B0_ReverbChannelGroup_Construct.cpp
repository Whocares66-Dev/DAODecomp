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

#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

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
    FMOD_REVERB_PROPERTIES off = FMOD_PRESET_OFF;
    unk4 = 0;
    unk0 = 0;
    propsA0 = off;
    fadeSeconds = 0.33f;
    props24 = off;
    props11C = off;
}
