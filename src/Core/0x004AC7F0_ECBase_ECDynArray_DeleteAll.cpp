// ECDynArray<PRCDownloadingContent*>::DeleteAll (one folded body for pointer elements with a virtual destructor in slot
// 4; ContentManager's destructor 0x004AF900 calls it on its offer, downloading and installed lists): deletes every
// element, then frees the storage or empties it.
#include "PRCDownloadingContent.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004AC7F0 ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll
template<> void ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll(bool freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i) {
        delete ElementAt(i);
    }
    if (freeStorage) {
        this->clear();
        std::vector<PRCDownloadingContent*>().swap(*this);
    } else {
        this->resize(0, 0);
    }
}
