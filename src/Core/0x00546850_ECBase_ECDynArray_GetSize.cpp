#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int GetSize();
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x00546850
unsigned int ECBase::ECDynArray<GraphicsStructures::ExportValue>::GetSize()
{
    if (first == 0) {
        return 0;
    }
    return ((int)last - (int)first) / 48;
}
