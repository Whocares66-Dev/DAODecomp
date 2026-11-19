namespace GUI {
namespace HeadPreset {
struct ModelWeight {
    int pad[3];
};
}
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    int unk0;
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x007B2780
void* ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At(unsigned int index)
{
    if (first != 0) {
        if (index < size()) {
            return &ElementAt(index);
        }
    }
    return &s_default;
}
