extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned int index) {
        if (index < size())
            return &ElementAt(index);
        return &s_default;
    }
    T* first;
    T* last;
    static T s_default;
};
}

namespace Graphics {
class MaterialPass;

class MaterialTechnique {
public:
    void* GetPass(unsigned int index);
    char pad0[0x34];
    ECBase::ECDynArray<Graphics::MaterialPass*> passes;
};
}

// FUNCTION: 0x00506EB0
void* Graphics::MaterialTechnique::GetPass(unsigned int index)
{
    if (passes.size() <= index)
        return 0;
    return *passes.At(index);
}
