#include <windows.h>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

class ReverbChannelGroup;
void __fastcall ReverbChannelGroup_UpdateFade(ReverbChannelGroup* group, float dt);

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace EclipsePrivate {
extern ReverbChannelGroup* g_nullReverbChannelGroup;

struct ReverbGroupVector {
    ReverbChannelGroup** _First;
    ReverbChannelGroup** _Last;

    unsigned size() const {
        return _First == 0 ? 0 : (unsigned)(_Last - _First);
    }
    __forceinline ReverbChannelGroup*& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return _First[i];
    }
    __forceinline ReverbChannelGroup*& at(unsigned i) {
        if (i < size()) return (*this)[i];
        return g_nullReverbChannelGroup;
    }
};

extern ReverbGroupVector s_reverbChannelGroups;



class CContentRenderer_FMOD : public CContentRenderer {
public:
    void Update(float dt);
};
}

extern char g_fmodUp;
extern void* g_fmodEventSystem;

// FUNCTION: 0x005C19A0
void EclipsePrivate::CContentRenderer_FMOD::Update(float dt)
{
    if (g_fmodUp != 0) {
        unsigned i = 0;
        unsigned count = s_reverbChannelGroups.size();
        for (i = 0; i < count; ++i) {
            if (s_reverbChannelGroups.at(i) != 0) {
                ReverbChannelGroup*& slot = s_reverbChannelGroups.at(i);
                ReverbChannelGroup_UpdateFade(slot, dt);
            }
        }
        void* ev = g_fmodEventSystem;
        if (ev != 0) {
            typedef void (__stdcall *VfFn)(void*);
            VfFn fn = (VfFn)((*(void***)ev)[2]);
            fn(ev);
        }
    }
}
