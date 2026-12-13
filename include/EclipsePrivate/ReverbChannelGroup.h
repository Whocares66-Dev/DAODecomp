#pragma once
#include <stddef.h>

#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

#include "ECBase/ECString.h"

namespace EclipsePrivate
{
class ReverbChannelGroup
{
  public:
    bool ApplyToDSP(FMOD_REVERB_PROPERTIES *props, float dryLevel); // 0x005BFC70
    void BlendFloat(float target, float start, float *out);         // 0x005BFC40
    void BlendInt(int target, int start, int *out);                 // 0x005BFC00
    bool CreateGroupAndDSP(const char *name, int id, ReverbChannelGroup *parent,
                           bool createDSP);                                                              // 0x005BFB40
    ECBase::ECString GetName();                                                                          // 0x005BE1C0
    ReverbChannelGroup();                                                                                // 0x005BF9B0
    ~ReverbChannelGroup();                                                                               // 0x005BFAE0
    void ReverbChannelGroup_UpdateFade(float dt);                                                        // 0x005C09A0
    bool ReverbChannelGroup_SetPreset(const ECBase::ECString &presetName, float fadeGate, float unused); // 0x005C23E0

    FMOD::ChannelGroup *group;           // +0x0
    FMOD::DSP *dsp;                      // +0x4
    ECBase::ECString name;               // +0x8
    FMOD_REVERB_PROPERTIES targetProps;  // +0x24
    FMOD_REVERB_PROPERTIES startProps;   // +0xA0
    FMOD_REVERB_PROPERTIES currentProps; // +0x11C
    float fadeRemaining;                 // +0x198
    float fadeSeconds;                   // +0x19C
    int reverbInstance;                  // +0x1A0
};
} // namespace EclipsePrivate
