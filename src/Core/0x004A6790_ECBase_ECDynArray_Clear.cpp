// ECDynArray<DADM::MessageEntry*>::Clear(bool): this element type's Clear deletes every entry first (PacketBuffer's
// messages, +0x19C), then frees or empties the storage as the header's Clear does.
#include "DADM/PacketBuffer.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004A6790 ECBase::ECDynArray<DADM::MessageEntry*>::Clear
template<> void ECBase::ECDynArray<DADM::MessageEntry*>::Clear(bool release)
{
    unsigned int count = (unsigned int)this->size();
    for (unsigned int i = 0; i < count; ++i) {
        DADM::MessageEntry* p = ElementAt(i);
        if (p != 0) {
            p->~MessageEntry();
            operator delete(p);
        }
    }
    if (release) {
        this->erase(this->begin(), this->end());
        std::vector<DADM::MessageEntry*>().swap(*this);
    } else {
        this->resize(0, 0);
    }
}
