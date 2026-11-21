#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
extern char DAT_00c3955c;

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0; T* first; T* last; int capacity;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned index) {
        if (index < size()) return checked(index);
        return *(T*)&DAT_00c3955c;
    }
};
}

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x280];
    float unk280;
    int unk284;
    float unk288;
    char pad1[0x2c0 - 0x28c];
    struct TattooEntry { std::wstring name; int component; };
    ECBase::ECDynArray<TattooEntry> tattoos;
    void SetMorphMaterialFloat(void* part, void* parameter, int component, float value);
    void QueueMorphUpdate();
    void SetTattooIntensity(float value);
};
}

// FUNCTION: 0x00803C80
void GUI::GUIPaperdoll::SetTattooIntensity(float value)
{
    unk288 = value;
    float minV = 0.000001f;
    if (!(unk280 < minV)) {
        if (tattoos.size() != 0) {
            {
                int comp = tattoos[(unsigned)unk280].component;
                {
                    std::wstring a(L"mml_vTattooParameters");
                    std::wstring b(L"FaceM1");
                    SetMorphMaterialFloat(&b, &a, comp, unk288);
                }
                QueueMorphUpdate();
            }
        }
    }
}
