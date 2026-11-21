#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)
class GWaitable;

class GWaitable {
public:
    bool Acquire(unsigned int timeout);
};
// FUNCTION: 0x00418100
bool GWaitable::Acquire(unsigned int timeout)
{
    GWaitable* object = this;
    int result = GAcquireInterface::AcquireOneOfMultipleObjects(&object, 1, timeout);
    return result == 0;
}
