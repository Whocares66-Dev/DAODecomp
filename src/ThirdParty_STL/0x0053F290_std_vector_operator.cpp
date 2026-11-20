extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace GraphicsStructures { class Dependency; }
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& at(unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    T& operator[](unsigned int index);
};
template<class T> T ECDynArray<T>::s_default;
// FUNCTION: 0x0053F290 ECBase::ECDynArray<GraphicsStructures::Dependency*>::operator[]
template<class T> T& ECDynArray<T>::operator[](unsigned int index) {
    if (index < size()) return at(index);
    return s_default;
}
template GraphicsStructures::Dependency*& ECDynArray<GraphicsStructures::Dependency*>::operator[](unsigned int);
}
