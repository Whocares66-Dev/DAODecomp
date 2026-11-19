namespace Renderer {
struct LightState;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)((unk8 - unk4) >> 2); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(T*)(unk4 + n * 4);
    }
    int pad0;
    int unk4;
    int unk8;
    static T s_default;
};
}

// FUNCTION: 0x00573280
void* ECBase::ECDynArray<Renderer::LightState*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
