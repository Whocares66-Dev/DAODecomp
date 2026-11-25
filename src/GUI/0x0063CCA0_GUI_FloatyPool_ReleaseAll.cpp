#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"
#include "IconFloaty.h"
#include "GUI/FloatyPool.h"
namespace GUI {
class IconFloaty;
}



namespace GUI {



// FUNCTION: 0x0063CCA0
template <class T>
void FloatyPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            T** ref;
            if (i < items.size()) {
                ref = VC8VectorFirst(items) + i;
            } else {
                ref = &ECBase::ECDynArray<IconFloaty*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template void FloatyPool<IconFloaty>::ReleaseAll();

}
