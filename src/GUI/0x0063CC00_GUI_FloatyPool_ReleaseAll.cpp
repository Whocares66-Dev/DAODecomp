#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"
#include "GUI/FloatyPool.h"
namespace GUI {
class StatsFloaty;
}



namespace GUI {

class StatsFloaty {
public:
    StatsFloaty();
};


// FUNCTION: 0x0063CC00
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
                ref = &ECBase::ECDynArray<StatsFloaty*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template void FloatyPool<StatsFloaty>::ReleaseAll();

}
