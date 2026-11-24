#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: void DeleteAll(bool release);
};
}
// FUNCTION: 0x006352C0
template<> void ECBase::ECDynArray<void*>::DeleteAll(bool release)
{
    size_t n = size();
    for (size_t i = 0; i < n; ++i) {
        void* p = (*this)[i];
        ::operator delete(p);
    }
    if (release) {
        clear();
        std::vector<void*> tmp;
        tmp.swap(*this);
    } else {
        resize(0, 0);
    }
}
