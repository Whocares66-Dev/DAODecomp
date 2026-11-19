namespace SmartData {
struct Attribute {
    int pad[4];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* GetAt(unsigned int index);
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x007F6950
SmartData::Attribute* ECBase::ECDynArray<SmartData::Attribute>::GetAt(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
