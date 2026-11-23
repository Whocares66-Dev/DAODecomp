#pragma once
#include <xutility>

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first; // +4
    T* last;  // +8
    T* end;   // +0x0C
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    const T& operator[](unsigned int i) const {
        if (i < size()) {
            if (!(i < size())) {
                _invalid_parameter_noinfo();
            }
            return *(first + i);
        }
        return s_default;
    }
    void* At(unsigned int n) {
        if (n < size()) return &(*this)[n];
        return &s_default;
    }
    T* GetOrDefault(unsigned int n) {
        if (first != 0) {
            if (n < size()) return &ElementAt(n);
        }
        return &s_default;
    }
};
}
