#include "TintBlock.h"
#include <vector>

struct Guard {
    Guard() {}
    ~Guard();
};



namespace ECBase {
class ECDynArray {
public:
    ECDynArray(unsigned int count);
    int pad0;
    TintBlock* first;
    TintBlock* last;
    TintBlock* capacityEnd;
    Guard guard;
};
}

// FUNCTION: 0x006B3F00
ECBase::ECDynArray::ECDynArray(unsigned int count)
    : first(0), last(0), capacityEnd(0)
{
    if (count > 0) {
        ((std::vector<TintBlock>*)this)->resize(count, TintBlock());
    }
}
