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
    int unkC;
    std::vector<unsigned int>* objects;
    void SetObject(unsigned int index, unsigned int value);
};
// FUNCTION: 0x00A5B950
void CDataArrays::SetObject(unsigned int index, unsigned int value)
{
    if (!objects) objects = new std::vector<unsigned int>(0);
    if (objects) {
        if (index >= objects->size()) objects->resize(index + 1);
        ((ECBase::ECDynArray<unsigned int>*)objects)->At(index) = value;
    }
}
