#include "OfferManager.h"
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

__forceinline AddInItem& PickElem(ECBase::ECDynArray<AddInItem>* a, AddInItem* first, unsigned int i) {
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first))) {
        _ReadBarrier();
        return first[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}
__forceinline AddInItem& PickValue(ECBase::ECDynArray<AddInItem>* a, AddInItem* first, unsigned int i) {
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first))) {
        _ReadBarrier();
        return a->RawFirst()[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}

// FUNCTION: 0x0049E4C0
void OfferManager::BuildPresentationLists()
{
    unsigned int v;
    unsigned int i = 0;
    if (addIns0.GetCount() > 0) {
        int off = 0;
        do {
            AddInItem* first = addIns0.RawFirst();
            const AddInItem* p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(1)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u30.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(2)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u40.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(4)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u50.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(8)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u60.push_back(v);
            }
            ++i;
            off += 0x1d0;
        } while (i < addIns0.GetCount());
    }
}
