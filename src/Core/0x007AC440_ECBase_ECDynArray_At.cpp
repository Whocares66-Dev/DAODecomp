class PartyTacticEntry;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned int index);
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
};
}

// FUNCTION: 0x007AC440
ECBase::ECDynArray<PartyTacticEntry*>* ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry*> >::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
