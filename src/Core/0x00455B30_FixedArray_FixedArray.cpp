#include <string.h>

struct FixedArray {
    FixedArray(unsigned int count);
    unsigned int* _Data;
    unsigned int _Count;
};

// FUNCTION: 0x00455B30
FixedArray::FixedArray(unsigned int count)
{
    _Data = 0;
    _Count = count;
    if (count > 0) {
        _Data = new unsigned int[count]();
    }
}
