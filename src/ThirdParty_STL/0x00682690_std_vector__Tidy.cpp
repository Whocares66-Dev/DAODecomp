#include <vector>
#include <utility>

namespace Core {
template<class T> struct VecOwner : public std::vector<T> {
    void VectorClear(bool freeStorage);
};

// FUNCTION: 0x00682690
template<class T> void VecOwner<T>::VectorClear(bool freeStorage)
{
    if (freeStorage) {
        this->clear();
        std::vector<T>().swap(*this);
        return;
    }
    if (!this->empty()) {
        this->resize(0);
    }
}

struct Elem8 { int a; int b; };
template struct VecOwner<Elem8>;
}
