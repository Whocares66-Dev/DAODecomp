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
    std::vector<float>* floats;
    void SetFloat(unsigned int index, float value);
};
// FUNCTION: 0x00A5B7D0
void CDataArrays::SetFloat(unsigned int index, float value)
{
    if (!floats) floats = new std::vector<float>(0);
    if (floats) {
        if (index >= floats->size()) floats->resize(index + 1);
        ((ECBase::ECDynArray<float>*)floats)->At(index) = value;
    }
}


