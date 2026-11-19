extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    int pad0;
    T* begin;
    T* end;
    static void* s_default;
};
}

// FUNCTION: 0x00822800
void* ECBase::ECDynArray<void*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
