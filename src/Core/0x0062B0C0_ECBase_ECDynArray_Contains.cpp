void __cdecl _invalid_parameter_noinfo();
namespace std { template<class A,class B> struct pair { A first; B second; }; }
namespace ECBase {
template<class T> class ECDynArray {
public:
    bool Contains(const T& value);
    int pad0; T* first; T* last;
    __forceinline T* endptr() { T* p = last; if (first > last) _invalid_parameter_noinfo(); return p; }
    struct Iter { ECDynArray* cont; T* ptr; };
    __forceinline Iter begin() { Iter i = {this, first}; if (first > last) _invalid_parameter_noinfo(); return i; }
    __forceinline Iter end() { Iter i = {this, last}; if (first > last) _invalid_parameter_noinfo(); return i; }
};
template<class T> __forceinline typename ECDynArray<T>::Iter find(typename ECDynArray<T>::Iter begin, typename ECDynArray<T>::Iter end, const T& value) {
    struct { T* unused; T* volatile ptr; } initial; initial.ptr = begin.ptr;
    while (begin.ptr != end.ptr) {
        if (begin.ptr->second == value.second && begin.ptr->first == value.first) break;
        ++begin.ptr;
    }
    return begin;
}
}
// FUNCTION: 0x0062B0C0
bool ECBase::ECDynArray<std::pair<unsigned int, unsigned int> >::Contains(const std::pair<unsigned int, unsigned int>& value) {
    std::pair<unsigned int, unsigned int>* e = endptr();
    Iter found = find<std::pair<unsigned int, unsigned int> >(begin(), end(), value);
    if (found.cont == 0 || found.cont != this) _invalid_parameter_noinfo();
    return found.ptr != e;
}

