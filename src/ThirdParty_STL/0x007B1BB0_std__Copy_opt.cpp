namespace std {
struct wstring { wstring& operator=(const wstring&); };
struct random_access_iterator_tag {};
struct _Nonscalar_ptr_iterator_tag {};
struct _Range_checked_iterator_tag {};
template<class T> T* _Copy_opt(T* first, T* last, T* result, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag) {
    if (first != last) do {
        *reinterpret_cast<wstring*>(result) = *reinterpret_cast<wstring*>(first);
        *reinterpret_cast<wstring*>(reinterpret_cast<char*>(result) + 0x1c) = *reinterpret_cast<wstring*>(reinterpret_cast<char*>(first) + 0x1c);
        *reinterpret_cast<int*>(reinterpret_cast<char*>(result) + 0x38) = *reinterpret_cast<int*>(reinterpret_cast<char*>(first) + 0x38);
        *reinterpret_cast<float*>(reinterpret_cast<char*>(result) + 0x3c) = *reinterpret_cast<float*>(reinterpret_cast<char*>(first) + 0x3c);
        first = reinterpret_cast<T*>(reinterpret_cast<char*>(first) + 0x40);
        result = reinterpret_cast<T*>(reinterpret_cast<char*>(result) + 0x40);
    } while (first != last);
    return result;
}
}
struct Rec40 { char bytes[0x40]; };
// FUNCTION: 0x007B1BB0 std::_Copy_opt<Rec40>
template Rec40* std::_Copy_opt(Rec40*, Rec40*, Rec40*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
