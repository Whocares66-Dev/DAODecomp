namespace std {
struct wstring {
    int unk0;
    wchar_t buf[8];
    unsigned length;
    unsigned capacity;
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    T* _First;
    T* _Last;
    __forceinline unsigned size() const { return _First == 0 ? 0 : (unsigned)(_Last - _First); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _First[i]; }
};
}
namespace EclipsePrivate {
class ReverbChannelGroup;
extern ReverbChannelGroup* g_nullReverbChannelGroup;
extern std::vector<ReverbChannelGroup*> s_reverbChannelGroups;
__forceinline ReverbChannelGroup*& ReverbGroupAt(unsigned i) {
    if (i < s_reverbChannelGroups.size()) return s_reverbChannelGroups[i];
    return g_nullReverbChannelGroup;
}

class ReverbChannelGroup {
public:
    ECBase::ECString GetName();
};

class CContentRenderer {
public:
    virtual ~CContentRenderer();
private:
    int pad4[15];
};

class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual bool SetReverb(const ECBase::ECString& name, float unused, float time);
private:
    int unk40;
    int unk44;
    ECBase::ECString names[3];
    char unk9C;
};
}

bool __cdecl SetReverbChannelGroupPreset(int index, const ECBase::ECString& name, float unused, float time);

// FUNCTION: 0x005C35F0
bool EclipsePrivate::CContentRenderer_FMOD::SetReverb(const ECBase::ECString& name, float unused, float time)
{
    if (s_reverbChannelGroups.size() >= 2) {
        ReverbChannelGroup* primary = ReverbGroupAt(1);
        ECBase::ECString previous = primary->GetName();
        if (SetReverbChannelGroupPreset(1, name, unused, time)) {
            unsigned channel = 2;
            for (int i = 1; i < 3; ++i, ++channel) {
                ReverbChannelGroup* group = ReverbGroupAt(channel);
                ECBase::ECString current = group->GetName();
                if (current == name) {
                    int j = 0;
                    ECBase::ECString* preset = names;
                    bool found = false;
                    for (; j < 3; ++j, ++preset) {
                        if (*preset == previous) {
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
                        SetReverbChannelGroupPreset(i + 1, previous, 0.0f, -1.0f);
                    }
                    return true;
                }
            }
            return true;
        }
    }
    return false;
}
