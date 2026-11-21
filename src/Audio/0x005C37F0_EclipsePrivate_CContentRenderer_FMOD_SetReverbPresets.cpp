extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
struct wstring {
    int alval;
    wchar_t buf[8];
    unsigned mysize;
    unsigned myres;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
template<class T> class vector {
public:
    unsigned size() const;
    int unk0;
    T* first;
    T* last;
};
}

namespace ECBase {
class ECString : public std::wstring {};
template<class T> struct ECDynArray : public std::vector<T> {
    static T s_default;
    __forceinline unsigned count() const {
        return this->first ? static_cast<unsigned>(this->last - this->first) : 0;
    }
    __forceinline const T& ElementAt(unsigned i) const {
        if (!(i < count())) _invalid_parameter_noinfo();
        return (*(T* volatile*)&this->first)[i];
    }
    __forceinline const T& operator[](unsigned i) const {
        if (i < count()) return ElementAt(i);
        return s_default;
    }
};
}

bool __cdecl SetReverbChannelGroupPreset(int index, const ECBase::ECString& name, float unused, float time);

namespace EclipsePrivate {
class CContentRenderer {
public:
    virtual ~CContentRenderer();
private:
    char pad4[0x3c];
};

class CContentRenderer_FMOD : public CContentRenderer {
public:
    CContentRenderer_FMOD();
    virtual ~CContentRenderer_FMOD();
    virtual void SetReverbPresets(const ECBase::ECDynArray<ECBase::ECString>& presets);
private:
    int unk40;
    int unk44;
    std::wstring names[3];
    char unk9C;
};
}

// FUNCTION: 0x005C37F0
void EclipsePrivate::CContentRenderer_FMOD::SetReverbPresets(const ECBase::ECDynArray<ECBase::ECString>& presets)
{
    for (unsigned i = 0; i < 3; ++i) {
        ECBase::ECString name;
        if (presets.size() > i) {
            name = presets[i];
        }
        names[i] = name;
        SetReverbChannelGroupPreset(i + 1, name, 0.0f, 0.0f);
    }
}
