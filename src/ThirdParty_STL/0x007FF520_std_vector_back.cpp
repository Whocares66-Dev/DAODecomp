void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    virtual void* Back();
    T* first;
    T* last;
    T* end;
    T* back();
};
template<class T> T* vector<T>::back() {
    T* result = last;
    T* begin = first;
    if (!(begin != 0)) _invalid_parameter_noinfo();
    if (result <= *(T**)((char*)begin + 4)) _invalid_parameter_noinfo();
    result = (T*)((char*)result - 4);
    if (result >= *(T**)((char*)begin + 8)) _invalid_parameter_noinfo();
    return result;
}
}
// FUNCTION: 0x007FF520 std::vector<unsigned int>::back
template unsigned int* std::vector<unsigned int>::back();
