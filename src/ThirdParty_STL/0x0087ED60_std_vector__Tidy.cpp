#include <vector>
#include "ECInput/Event.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}
// This source-shaped wrapper is shared with the proven ECDynArray::Clear implementations.
// FUNCTION: 0x0087ED60
template<class T> void ECBase::ECDynArray<T>::Clear(bool release)
{
    if (release) {
        this->erase(this->begin(), this->end());
        std::vector<T>().swap(*this);
    } else {
        if (!this->empty()) {
            // Preserve the original uninitialized fill argument; resizing to zero never uses it.
            int unused[sizeof(T) / sizeof(int)];
            this->resize(0, *reinterpret_cast<T*>(unused));
        }
    }
}
template void ECBase::ECDynArray<ECInput::Event>::Clear(bool);

