#include "ECBase/ECDynArray.h"
class D3DAdapterInfo {
public:
    ~D3DAdapterInfo();
};
class CD3DEnumeration {
public:
    int pad0[0x5c / 4];
    ECBase::ECDynArray<D3DAdapterInfo*> list5c;
    void ClearAdapterInfoList();
};
// FUNCTION: 0x0086DC10
void CD3DEnumeration::ClearAdapterInfoList()
{
    ECBase::ECDynArray<D3DAdapterInfo*>* v = &list5c;
    unsigned count = v->size();
    unsigned i = 0;
    if (count > 0) {
        do {
            D3DAdapterInfo* d = (*v)[i];
            if (d != 0) {
                d->~D3DAdapterInfo();
                ::operator delete(d);
            }
            ++i;
        } while (i < count);
    }
    v->Clear(false);
}
