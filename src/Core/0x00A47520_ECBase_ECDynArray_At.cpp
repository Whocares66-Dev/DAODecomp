struct ECElem12 {
    int pad[3];
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
};
}

extern int DAT_00C4C0C4;

// FUNCTION: 0x00A47520
void* ECBase::ECDynArray<ECElem12>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &DAT_00C4C0C4;
}
