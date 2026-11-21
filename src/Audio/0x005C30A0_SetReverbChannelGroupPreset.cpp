namespace ECBase { class ECString; }

class ReverbChannelGroup {
public:
    bool ReverbChannelGroup_SetPreset(const ECBase::ECString& name, float fade, float unused);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    T* _First;
    T* _Last;

    __forceinline unsigned size() const {
        return _First == 0 ? 0 : (unsigned)(_Last - _First);
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return _First[i];
    }
};
}

namespace EclipsePrivate {
extern std::vector<ReverbChannelGroup*> s_reverbChannelGroups;
extern ReverbChannelGroup* g_nullReverbChannelGroup;

__forceinline ReverbChannelGroup*& ReverbGroupAt(unsigned i) {
    if (i < s_reverbChannelGroups.size())
        return s_reverbChannelGroups[i];
    return g_nullReverbChannelGroup;
}
}

extern float g_reverbDefaultFadeSeconds;

// FUNCTION: 0x005C30A0
bool SetReverbChannelGroupPreset(int index, const ECBase::ECString& name, float unused, float time)
{
    using namespace EclipsePrivate;
    if (index < (int)s_reverbChannelGroups.size() && index > 0) {
        ReverbChannelGroup* group = ReverbGroupAt(index);
        if (group) {
            float fade = g_reverbDefaultFadeSeconds;
            if (time >= 0.0f)
                fade = time;
            return group->ReverbChannelGroup_SetPreset(name, fade, 0.0f);
        }
    }
    return false;
}
