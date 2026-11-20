namespace Core {
template<class T> class Vector {
public:
    T* VectorAt(unsigned int index);
    __forceinline unsigned int size() const { return last ? (unsigned int)(end-last) : 0; }
    T* first; T* last; T* end;
};
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned char TryGet(unsigned int index, unsigned int* out);
    int pad0; Core::Vector<T> vec;
};
}
// FUNCTION: 0x007C58F0
unsigned char ECBase::ECDynArray<unsigned int>::TryGet(unsigned int index, unsigned int* out)
{
    unsigned char result = 0;
    if (out && index < vec.size()) {
        *out = *vec.VectorAt(index);
        result = 1;
    }
    return result;
}
