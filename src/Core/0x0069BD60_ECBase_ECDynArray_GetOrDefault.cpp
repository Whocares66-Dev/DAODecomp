void __cdecl _invalid_parameter_noinfo();

namespace std {
struct wstring {
    int pad[7];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* GetOrDefault(unsigned int index);
    int pad0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

// FUNCTION: 0x0069BD60
void* ECBase::ECDynArray<std::wstring>::GetOrDefault(unsigned int index)
{
    if (first != 0) {
        if (index < size()) {
            return &ElementAt(index);
        }
    }
    return &s_default;
}
