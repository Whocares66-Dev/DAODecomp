namespace SmartData {
struct Attribute {
    int pad[4];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void* GetAt(unsigned int index);
    int pad0;
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x005E06A0
void* ECBase::ECDynArray<SmartData::Attribute>::GetAt(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}
