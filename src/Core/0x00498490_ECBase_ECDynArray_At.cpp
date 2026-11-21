struct Offer { int pad[0x5d]; };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        T* p = first + index;
        if (!this) _invalid_parameter_noinfo();
        return *p;
    }
    int unk0;
    T* first;
    T* last;
    static T s_default;
};
}
// FUNCTION: 0x00498490
void* ECBase::ECDynArray<Offer>::At(unsigned int index) {
    if (index < size()) return &(*this)[index];
    return &s_default;
}

