void __cdecl _invalid_parameter_noinfo();
struct Elem4 { int x; };
namespace std {
template<class T> class vector {
public:
    virtual void* Back();
    virtual void* operator=(void* other);
    virtual void unk2(); virtual void unk3(); virtual void unk4(); virtual void unk5();
    T* first;
    T* last;
    T* begin();
};
template<class T> T* vector<T>::begin() {
    int count = 0;
    T* f = first;
    if (f != 0) count = last - f;
    if (f != 0 && count != 0) {
        if (f > last) _invalid_parameter_noinfo();
        if (f >= last) _invalid_parameter_noinfo();
        return f;
    }
    return 0;
}
}
// FUNCTION: 0x005C91F0 std::vector<Elem4>::begin
template Elem4* std::vector<Elem4>::begin();
