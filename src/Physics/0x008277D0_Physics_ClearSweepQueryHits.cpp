#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeBuffer);
};
// FUNCTION: 0x008277D0
 template<class T> void ECDynArray<T>::Clear(bool freeBuffer) {
    if (freeBuffer) {
        clear();
        std::vector<T>().swap(*this);
    } else if (!empty()) {
        resize(0, NxMat34(false));
    }
}
template class ECDynArray<NxMat34>;
}



