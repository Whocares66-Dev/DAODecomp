// Supply the out-of-line copy assignment missing from the VC8 string specialization.
#include <xstring>
#define replace(...) operator=(const basic_string&); basic_string& replace(__VA_ARGS__)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef replace
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

namespace ECBase {

template<class T> struct ECDynArray : public std::vector<T> {
    static T s_default;
    __forceinline unsigned count() const {
        return this->_Myfirst ? static_cast<unsigned>(this->_Mylast - this->_Myfirst) : 0;
    }
    __forceinline const T& ElementAt(unsigned i) const {
        if (!(i < count())) _invalid_parameter_noinfo();
        return (*(T* volatile*)&this->_Myfirst)[i];
    }
    __forceinline const T& operator[](unsigned i) const {
        if (i < count()) return ElementAt(i);
        return s_default;
    }
};
}

bool __cdecl SetReverbChannelGroupPreset(int index, const ECBase::ECString& name, float unused, float time);

namespace EclipsePrivate {
class CContentRenderer_FMOD : public CContentRenderer {
public:
    CContentRenderer_FMOD();
    virtual ~CContentRenderer_FMOD();
    virtual void SetReverbPresets(void* names);
private:
    int unk40;
    int unk44;
    ECBase::ECString names[3];
    char unk9C;
};
}

// Keep string destruction out of line and preserve the original stack protection.
#pragma inline_depth(0)
#pragma strict_gs_check(on)
// FUNCTION: 0x005C37F0
void EclipsePrivate::CContentRenderer_FMOD::SetReverbPresets(void* namesArg)
{
    const ECBase::ECDynArray<ECBase::ECString>& presets = *(const ECBase::ECDynArray<ECBase::ECString>*)namesArg;
    for (unsigned i = 0; i < 3; ++i) {
        ECBase::ECString name;
        if (presets.size() > i) {
            name = presets[i];
        }
        names[i] = name;
        SetReverbChannelGroupPreset(i + 1, (const ECBase::ECString&)name, 0.0f, 0.0f);
    }
}



