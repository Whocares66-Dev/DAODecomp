#include "ItemMove.h"

// These specializations expose the out-of-line array operations used here.
namespace std {
template<> struct vector<unsigned int> : ECBase::ECDynArray<unsigned int> {
    unsigned int size() const;
    void append(void* other);
};
template<> struct vector<void*> : ECBase::ECDynArray<void*> {
    bool empty();
};
}

template<class T> inline const T& ItemListAt(const std::vector<T>& list, unsigned int i)
{
    unsigned n = list.first == 0 ? 0 : (unsigned)(list.last-list.first);
    if (i < n) {
        if (!(i < (list.first == 0 ? 0 : (unsigned)(list.last-list.first)))) _invalid_parameter_noinfo();
        return list.first[i];
    }
    return ECBase::ECDynArray<T>::s_default;
}

#pragma strict_gs_check(on)
// FUNCTION: 0x00762D60
ItemMove ItemLocation_MoveItemList(const std::vector<CCItem*>& list, ItemLocation* dest)
{
    ItemMove result;
    result.success = 1;
    for (unsigned int i = 0; i < reinterpret_cast<const std::vector<unsigned int>&>(list).size(); ++i) {
        ItemMove local = ItemLocation::MoveItemFindingPlace(ItemListAt(list, i), dest);
        if (!local.success) {
            result.success = 0;
        }
        if (!reinterpret_cast<std::vector<void*>&>(local.displaced).empty()) {
            reinterpret_cast<std::vector<unsigned int>*>(&result.displaced)->append(&local.displaced);
        }
    }
    return result;
}
