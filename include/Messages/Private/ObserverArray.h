#pragma once
#include <vector>

namespace Core {
template<class T> struct VectorOps {
    void VectorRemoveValue(T& value);
    int VectorIndexOf(T* value);
    void push_back(T* value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray() {}
    ECDynArray(const ECDynArray& source) : std::vector<T>(source) {}
    void Clear(bool keep);
    void DestroyAll(bool freeStorage);
};
}
