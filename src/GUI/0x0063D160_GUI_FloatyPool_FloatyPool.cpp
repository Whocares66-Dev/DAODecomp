#include "ECBase/ECDynArray.h"
#include "GUI/FloatyPool.h"

namespace GUI {
class OffscreenIndicatorFloaty;
}

// the exe calls the size out of line (std::vector<unsigned int>::size 0x0067D390, one folded body)
template<> std::vector<GUI::OffscreenIndicatorFloaty*>::size_type std::vector<GUI::OffscreenIndicatorFloaty*>::size() const;

namespace GUI {

// FUNCTION: 0x0063D160
template <class T>
FloatyPool<T>::~FloatyPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (chunks.size() > 0) {
        do {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < chunks.size());
    }
}

template FloatyPool<OffscreenIndicatorFloaty>::~FloatyPool();

}
