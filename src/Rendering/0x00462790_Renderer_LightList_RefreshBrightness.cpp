extern "C" void __cdecl _invalid_parameter_noinfo(void);

// The reference header carries a separate, layout-only vector declaration.
#define vector LightReferenceVector
#include "Renderer/ObjectNodeLightReference.h"
#undef vector
#include "GraphicsStructures/ObjectNodeLight.h"

namespace General {
template<class T> class SafePointer {
public:
    T* value; int unk4;
    __declspec(noinline) T* Get() { return value; }
};
}

namespace Renderer {
template<class T> class VectorAtOrEmpty { public: static T s_default; };

class LightList {
public:
    char pad0[0xc];
    General::SafePointer<ObjectNodeLightReference>* begin;
    General::SafePointer<ObjectNodeLightReference>* end;
    unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
    General::SafePointer<ObjectNodeLightReference>& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(begin + i);
    }
    General::SafePointer<ObjectNodeLightReference>* At(unsigned i) {
        if (i < size()) return &(*this)[i]; return &VectorAtOrEmpty<General::SafePointer<ObjectNodeLightReference> >::s_default;
    }
    void RefreshBrightness();
    static General::SafePointer<ObjectNodeLightReference> s_default;
};
}

class Stub {
public:
    char* value;
    __declspec(noinline) char* GetDword_0x0() { return value; }
};

// FUNCTION: 0x00462790
void Renderer::LightList::RefreshBrightness()
{
    int count;
    if (begin == 0) {
        count = 0;
    } else {
        count = (int)(end - begin);
    }
    int i = 0;
    if (count > 0) {
        General::SafePointer<ObjectNodeLightReference>* e;
        do {
            e = At(i);
            if (e->Get()->unk18) {
                reinterpret_cast<GraphicsStructures::ObjectNodeLight*>(e->Get()->unk18)->RefreshBrightness();
            }
            ++i;
        } while (i < count);
    }
}

