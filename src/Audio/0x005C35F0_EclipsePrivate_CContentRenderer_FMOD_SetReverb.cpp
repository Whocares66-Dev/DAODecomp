#pragma inline_depth(0)
#include "ECBase/ECString.h"
#include "EclipsePrivate/CContentRenderer.h"

namespace EclipsePrivate {
class ReverbChannelGroup;
extern ReverbChannelGroup* g_nullReverbChannelGroup;
// This engine container stores its first pointer at offset zero.
struct ReverbGroupVector {
    ReverbChannelGroup** _First;
    ReverbChannelGroup** _Last;
    __forceinline unsigned size() const { return _First == 0 ? 0 : (unsigned)(_Last - _First); }
    __forceinline ReverbChannelGroup*& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _First[i]; }
};
extern ReverbGroupVector s_reverbChannelGroups;
__forceinline ReverbChannelGroup*& ReverbGroupAt(unsigned i) {
    if (i < s_reverbChannelGroups.size()) return s_reverbChannelGroups[i];
    return g_nullReverbChannelGroup;
}

class ReverbChannelGroup {
public:
    ECBase::ECString GetName();
};

class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual bool SetReverb(void* nameWString, float unused, float time);
private:
    int unk40;
    int unk44;
    ECBase::ECString names[3];
    char unk9C;
};
}

bool __cdecl SetReverbChannelGroupPreset(int index, const ECBase::ECString& name, float unused, float time);

#pragma strict_gs_check(on)
// FUNCTION: 0x005C35F0
bool EclipsePrivate::CContentRenderer_FMOD::SetReverb(void* nameWString, float unused, float time)
{
    const ECBase::ECString& name = *(const ECBase::ECString*)nameWString;
    if (s_reverbChannelGroups.size() >= 2) {
        ReverbChannelGroup* primary = ReverbGroupAt(1);
        ECBase::ECString previous = primary->GetName();
        if (SetReverbChannelGroupPreset(1, name, unused, time)) {
            unsigned channel = 2;
            for (int i = 1; i < 3; ++i, ++channel) {
                ReverbChannelGroup* group = ReverbGroupAt(channel);
                ECBase::ECString current = group->GetName();
                if (((ECBase::ECString&)current) == name) {
                    int j = 0;
                    ECBase::ECString* preset = names;
                    bool found = false;
                    for (; j < 3; ++j, ++preset) {
                        if (*preset == (const ECBase::ECString&)previous) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        preset = names;
                        int nextChannel = 2;
                        for (int j = 0; j < 3; ++j, ++preset) {
                            if (!(*preset == name)) {
                                SetReverbChannelGroupPreset(nextChannel, *preset, unused, time);
                                ++nextChannel;
                                if (nextChannel > 3) break;
                            }
                        }
                    } else {
                        SetReverbChannelGroupPreset(i + 1, (const ECBase::ECString&)previous, 0.0f, -1.0f);
                    }
                    return true;
                }
            }
            return true;
        }
    }
    return false;
}
