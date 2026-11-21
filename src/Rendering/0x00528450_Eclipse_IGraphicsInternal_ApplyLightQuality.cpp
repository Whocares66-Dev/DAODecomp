#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* m_begin;
    T* m_end;
    unsigned size() const { return m_begin == 0 ? 0 : (unsigned)(m_end - m_begin); }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return m_begin[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace Graphics {
class ISceneInstance;
}

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x58];
    Graphics::ISceneInstance* field58;
    char pad1[0x64 - 0x5c];
    ECBase::ECDynArray<Graphics::ISceneInstance*> offscreenScenes;

    void ApplyLightQuality();
    void ApplySceneLightQuality(Graphics::ISceneInstance* scene);
};
}

// FUNCTION: 0x00528450
void Eclipse::IGraphicsInternal::ApplyLightQuality()
{
    unsigned i;
    if (field58 != 0)
        ApplySceneLightQuality(field58);
    for (i = 0; i < offscreenScenes.size(); i++) {
        Graphics::ISceneInstance*& p = offscreenScenes[i];
        if (p != 0) {
            ApplySceneLightQuality(offscreenScenes[i]);
        }
    }
}
