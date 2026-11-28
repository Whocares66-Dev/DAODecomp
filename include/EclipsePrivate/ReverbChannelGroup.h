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
    bool ReverbChannelGroup_SetPreset(const ECBase::ECString &presetName, float fadeGate, float unused); // 0x005C23E0

    FMOD::ChannelGroup *group;       // +0x0
    FMOD::DSP *dsp;                  // +0x4
    ECBase::ECString name;           // +0x8
    FMOD_REVERB_PROPERTIES props24;  // +0x24
    FMOD_REVERB_PROPERTIES propsA0;  // +0xA0
    FMOD_REVERB_PROPERTIES props11C; // +0x11C
    float unk198;                    // +0x198
    float fadeSeconds;               // +0x19C
    int unk1A0;                      // +0x1A0
};
} // namespace EclipsePrivate
typedef char
    EclipsePrivate__ReverbChannelGroup_off_group[offsetof(EclipsePrivate::ReverbChannelGroup, group) == 0x0 ? 1 : -1];
typedef char
    EclipsePrivate__ReverbChannelGroup_off_dsp[offsetof(EclipsePrivate::ReverbChannelGroup, dsp) == 0x4 ? 1 : -1];
typedef char
    EclipsePrivate__ReverbChannelGroup_off_name[offsetof(EclipsePrivate::ReverbChannelGroup, name) == 0x8 ? 1 : -1];
typedef char
    EclipsePrivate__ReverbChannelGroup_off_props24[offsetof(EclipsePrivate::ReverbChannelGroup, props24) == 0x24 ? 1
                                                                                                                 : -1];
typedef char
    EclipsePrivate__ReverbChannelGroup_off_propsA0[offsetof(EclipsePrivate::ReverbChannelGroup, propsA0) == 0xA0 ? 1
                                                                                                                 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_props11C
    [offsetof(EclipsePrivate::ReverbChannelGroup, props11C) == 0x11C ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_unk198[offsetof(EclipsePrivate::ReverbChannelGroup, unk198) == 0x198
                                                               ? 1
                                                               : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_fadeSeconds
    [offsetof(EclipsePrivate::ReverbChannelGroup, fadeSeconds) == 0x19C ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_unk1A0[offsetof(EclipsePrivate::ReverbChannelGroup, unk1A0) == 0x1A0
                                                               ? 1
                                                               : -1];
