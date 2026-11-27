// Candidate for 0x007D7AC0 ECBase::ECDynArray<Resources>::SwapRemoveAt.

#include "Resources.h"
#include "ECBase/ECDynArray.h"

template<> void std::vector<Resources>::resize(std::vector<Resources>::size_type, Resources);

// FUNCTION: 0x007D7AC0
template<> void ECBase::ECDynArray<Resources>::SwapRemoveAt(unsigned int index)
{
    if (this->_Myfirst == 0) {
        return;
    }
    if (index < this->size()) {
        Resources& last = *(this->end() - 1);
        *(this->begin() + index) = last;
        this->resize(this->InlineSize() - 1);
    }
}
