namespace std { class wstring { int pad[7]; }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <string.h>
namespace Graphics {
class MaterialObjectInstance {
public:
    void SetFloatParameter(const std::wstring& name, float* value, bool flag);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    T* capacity;

    unsigned size() const {
        return begin == 0 ? 0 : (unsigned)(end - begin);
    }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return begin[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return at(i);
        return s_default;
    }
    static T s_default;
};
}

namespace GraphicsStructures {
    class ObjectNode {
    public:
        int pad0[0x10 / 4];
        ECBase::ECDynArray<ObjectNode*> children;
        int pad1[(0x150 - 0x20) / 4];
        Graphics::MaterialObjectInstance* material;
    };

    void __cdecl SetNodeTreeFloatParameter(ObjectNode* node, const std::wstring& name, float value);
}

// FUNCTION: 0x00555D30
void __cdecl GraphicsStructures::SetNodeTreeFloatParameter(ObjectNode* node, const std::wstring& name, float value)
{
    ObjectNode* n = node;
    if (n->material != 0) {
        n->material->SetFloatParameter(name, &value, false);
    }
    for (unsigned i = 0; i < n->children.size(); ++i) {
        SetNodeTreeFloatParameter(n->children[i], name, value);
    }
}
