#include "ECBase/ECDynArray.h"

// The element class is unknown (the address library's unk_ptr): one folded body for every array of pointers to a class
// whose deleting destructor is its fifth slot.
class unk_ptr {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual ~unk_ptr();
};

// FUNCTION: 0x0068F840
template<> void ECBase::ECDynArray<unk_ptr*>::DestroyAll(char freeStorage)
{
    unsigned int n = this->size();
    for (unsigned int i = 0; i < n; ++i) {
        unk_ptr* p = std::vector<unk_ptr*>::operator[](i);
        if (p != 0) {
            delete p;
        }
    }
    if (freeStorage) {
        erase(begin(), end());
        std::vector<unk_ptr*>().swap(*this);
        return;
    }
    resize(0);
}
