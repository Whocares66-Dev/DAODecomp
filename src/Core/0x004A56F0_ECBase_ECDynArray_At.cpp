namespace DADM {
struct ContentEntry;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int GetSize() const { return unk4 == 0 ? 0 : (unsigned int)((unk8 - unk4) >> 2); }
    T& operator[](unsigned int n) {
        if (!(n < GetSize())) _invalid_parameter_noinfo();
        return *(reinterpret_cast<T*>(unk4) + n);
    }
    int pad0;
    int unk4;
    int unk8;
    static void* s_default;
};
}

// FUNCTION: 0x004A56F0
void* ECBase::ECDynArray<DADM::ContentEntry*>::At(unsigned int index)
{
    if (index < GetSize()) {
        return &(*this)[index];
    }
    return &s_default;
}
