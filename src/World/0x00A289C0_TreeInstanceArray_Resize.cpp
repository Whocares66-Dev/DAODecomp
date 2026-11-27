#include "TreeInstanceArray.h"
#include "TreeInstance.h"

template <class T> __forceinline void CopyRotation(T& d, const TreeInstance& s) {
    d.f20 = s.rot.f20;
    d.f24 = s.rot.f24;
    d.f28 = s.rot.f28;
    d.f2C = s.rot.f2C;
}

// FUNCTION: 0x00A289C0
void TreeInstanceArray::Resize(unsigned int n)
{
    unsigned int zero = 0;
    TreeInstance* nd = (TreeInstance*)zero;
    if (n > zero) {
        nd = new TreeInstance[n];
        unsigned int m = count;
        if (n < (unsigned int)count) {
            m = n;
        }
        for (unsigned int i = 0; i < m; ++i) {
            TreeInstance* s = &data[i];
            TreeInstance* d = &nd[i];
            d->id = s->id;
            d->vec = s->vec;
            CopyRotation(d->rot, *s);
            d->f30 = s->f30;
            d->ints34 = s->ints34;
            d->c44 = s->c44;
        }
        if (data) {
            delete[] data;
        }
        count = n;
        data = nd;
    } else {
        Clear();
    }
}
