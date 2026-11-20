namespace std {
template<class T> T* __stdcall _Uninit_fill_n(T* first, unsigned int count, const T* val)
{
    unsigned int n = count;
    T* p = first;
    for (; 0 < n; --n, ++p)
        *p = *val;
    return first + count;
}
template unsigned char* __stdcall _Uninit_fill_n<unsigned char>(unsigned char*, unsigned int, const unsigned char*);
}
// FUNCTION: 0x00A2DFA0 std::_Uninit_fill_n<unsigned char *>
