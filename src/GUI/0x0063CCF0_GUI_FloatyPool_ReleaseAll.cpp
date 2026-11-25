#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"
#include "ActionBarFloaty.h"
#include "GUI/FloatyPool.h"
namespace GUI {
class ActionBarFloaty;
}



namespace GUI {



// FUNCTION: 0x0063CCF0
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
                ref = &ECBase::ECDynArray<ActionBarFloaty*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template void FloatyPool<ActionBarFloaty>::ReleaseAll();

}
