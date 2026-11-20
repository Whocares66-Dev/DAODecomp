extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    void resize(unsigned int count);
    __forceinline T& operator[](unsigned int index) { if (!(index < size())) _invalid_parameter_noinfo(); return first[index]; }
    __forceinline unsigned int size() const { return first ? (unsigned int)(last - first) : 0; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& At(unsigned int index) {
        T* data = this->first;
        unsigned int count = this->size();
        if (index < count) return std::vector<T>::operator[](index);
        return s_default;
    }
};
}
class CDataArrays {
public:
    virtual ~CDataArrays();
    int unk4;
    int unk8;
    std::vector<unsigned int>* flags;
    void SetFlag(unsigned int index, int value);
};
// FUNCTION: 0x00A5B890
void CDataArrays::SetFlag(unsigned int index, int value)
{
    if (!flags) flags = new std::vector<unsigned int>(0);
    if (flags) {
        if (index >= flags->size()) flags->resize(index + 1);
        ((ECBase::ECDynArray<int>*)flags)->At(index) = value;
    }
}
