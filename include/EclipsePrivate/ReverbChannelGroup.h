#pragma once
// Drafted by tools/gen_headers.py for EclipsePrivate::ReverbChannelGroup: verify and fix; every line is from what matched files prove.
#include <string>
#include <stddef.h>
class FMOD_REVERB_PROPERTIES; class ReverbChannelGroup; class ReverbProps;
namespace FMOD { class DSP; }

namespace EclipsePrivate {
class ReverbChannelGroup {
public:
    bool ApplyToDSP(ReverbProps* props, float value);  // 0x005BFC70
    void BlendFloat(float target, float start, float* out);  // 0x005BFC40
    void BlendInt(int target, int start, int* out);  // 0x005BFC00
    bool CreateGroupAndDSP(const char* name, int id, ReverbChannelGroup* parent, bool createDSP);  // 0x005BFB40
    std::wstring GetName();  // 0x005BE1C0
    ReverbChannelGroup();  // 0x005BF9B0
    ~ReverbChannelGroup();  // 0x005BFAE0

    int unk0;  // +0x0
    FMOD::DSP* dsp;  // +0x4
    std::wstring name;  // +0x8
    char props24[124];  // +0x24, type FMOD_REVERB_PROPERTIES has no real header yet: bytes
    char propsA0[124];  // +0xA0, type FMOD_REVERB_PROPERTIES has no real header yet: bytes
    char props11C[124];  // +0x11C, type FMOD_REVERB_PROPERTIES has no real header yet: bytes
    float unk198;  // +0x198
    float fadeSeconds;  // +0x19C
    int unk1A0;  // +0x1A0
};
}
typedef char EclipsePrivate__ReverbChannelGroup_off_unk0[offsetof(EclipsePrivate::ReverbChannelGroup, unk0) == 0x0 ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_dsp[offsetof(EclipsePrivate::ReverbChannelGroup, dsp) == 0x4 ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_name[offsetof(EclipsePrivate::ReverbChannelGroup, name) == 0x8 ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_props24[offsetof(EclipsePrivate::ReverbChannelGroup, props24) == 0x24 ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_propsA0[offsetof(EclipsePrivate::ReverbChannelGroup, propsA0) == 0xA0 ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_props11C[offsetof(EclipsePrivate::ReverbChannelGroup, props11C) == 0x11C ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_unk198[offsetof(EclipsePrivate::ReverbChannelGroup, unk198) == 0x198 ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_fadeSeconds[offsetof(EclipsePrivate::ReverbChannelGroup, fadeSeconds) == 0x19C ? 1 : -1];
typedef char EclipsePrivate__ReverbChannelGroup_off_unk1A0[offsetof(EclipsePrivate::ReverbChannelGroup, unk1A0) == 0x1A0 ? 1 : -1];
