// ECDynArray<AddInItem>::At: the element's address when the index is in range (the checked access), else s_default's.
#include "AddInItem.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004AA9A0 ECBase::ECDynArray<AddInItem>::At
template<> void* ECBase::ECDynArray<AddInItem>::At(unsigned int index)
{
    AddInItem* result;
    if (index < InlineSize()) {
        result = &CheckedAt(index);
    } else {
        result = &s_default;
    }
    return result;
}
