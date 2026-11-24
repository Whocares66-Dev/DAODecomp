// best attempt, score 4 (0 = match), Claude Sonnet (subscription): 0 bytes differ (score 4 only from a name reference problem). NAME: 0x005BE1C0 ReverbChannelGroup_GetName cannot be right because it is a free function taking this in ecx (LTCG-style) plus one stack arg for a hidden std::wstring return; C++ cannot spell a free function with that convention, and the matched src/Audio/0x005BE1C0 file declares it as ReverbChannelGroup::GetName; tried member named ReverbChannelGroup_GetName too, still flagged. Source shape that gives identical bytes: for(unsigned i=1;i<g.size();++i){std::wstring sys; p=&g.at(i); Format(&sys, L"<%s>SYS, ", p->GetName().c_str()); out->append(sys);} with forceinline size(){if(!_First)return 0; f=_First; return _Last-f;} and at(i){if(i<size())return _First[i]; return g_nullReverbChannelGroup;}; wstring stand-in has real layout (pad0,_Bx,_Mysize,_Myres) with c_str() = _Myres>=8?_Ptr:_Buf. See best.cpp / candidate.cpp.
#include <windows.h>
#include "ECBase/ECString.h"



namespace EclipsePrivate {
class ReverbChannelGroup {
public:
    ECBase::ECString GetName();
};

struct ReverbGroupVector {
    int unk0;
    ReverbChannelGroup** _First;
    ReverbChannelGroup** _Last;
    __forceinline unsigned size() const { if (!_First) return 0; ReverbChannelGroup** f = _First; return (unsigned)(_Last - f); }
    __forceinline ReverbChannelGroup*& at(unsigned i);
};
extern ReverbGroupVector g_reverbChannelGroups;
extern ReverbChannelGroup* g_nullReverbChannelGroup;
__forceinline ReverbChannelGroup*& ReverbGroupVector::at(unsigned i) {
    if (i < size()) return _First[i];
    return g_nullReverbChannelGroup;
}

class CContentRenderer_FMOD {
public:
    bool GetReverbDebugText(void* out);
};
}

// FUNCTION: 0x005C17A0
bool EclipsePrivate::CContentRenderer_FMOD::GetReverbDebugText(void* out)
{
    for (unsigned i = 1; i < g_reverbChannelGroups.size(); ++i) {
        ECBase::ECString sys;
        ReverbChannelGroup** p = &g_reverbChannelGroups.at(i);
        ECBase::ECString::Format((void*)&sys, (unsigned short*)L"<%s>SYS, ", (*p)->GetName().c_str());
        ((ECBase::ECString*)out)->append(sys);
    }
    return true;
}
