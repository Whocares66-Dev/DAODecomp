extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class Stub { public: void* GetAddress_0xC(); };
class PRCInstalledContent;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& ElementAt(unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        T* slot = first + n; _ReadWriteBarrier(); return *slot;
    }
    __forceinline T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        if (n < size()) return ElementAt(n);
        return s_default;
    }
    __forceinline T At(unsigned index) {
        if (index < size()) return (*this)[index];
        return s_default;
    }
};
}
namespace GUI {
class GUIContentManager {
public:
    char pad0[0x88];
    Stub unk88;
    unsigned ContentIdAt(unsigned index);
};
}
// FUNCTION: 0x004AAA40
unsigned GUI::GUIContentManager::ContentIdAt(unsigned index) {
    unsigned result = 0;
    ECBase::ECDynArray<PRCInstalledContent*>* a = (ECBase::ECDynArray<PRCInstalledContent*>*)unk88.GetAddress_0xC();
    if (index < a->size()) result = (unsigned)a->At(index);
    return result;
}
