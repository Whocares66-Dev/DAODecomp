#include "ItemMove.h"
#include "CCItem.h"

// The exe calls the arrays' size and empty out of line (0x0067D390, 0x0086BEE0, one folded body each for all
// pointer and 4-byte element types); the indexing is ECDynArray's own, inline.
namespace std {
template<> unsigned int vector<unsigned int>::size() const;
template<> bool vector<void*>::empty() const;
}

// FUNCTION: 0x00762D60
ItemMove ItemLocation::MoveItemList(ECBase::ECDynArray<CCItem*>& list, ItemLocation* dest)
{
    ItemMove result;
    result.success = 1;
    for (unsigned int i = 0; i < reinterpret_cast<std::vector<unsigned int>&>(list).size(); ++i) {
        ItemMove local = ItemLocation::MoveItemFindingPlace(list[i], dest);
        if (!local.success) {
            result.success = 0;
        }
        if (!reinterpret_cast<std::vector<void*>&>(local.displaced).empty()) {
            result.displaced.append(&local.displaced);
        }
    }
    return result;
}
