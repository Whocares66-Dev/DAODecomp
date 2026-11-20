#include <string.h>

struct Buffer {
    unsigned short* data;
    unsigned count;
    void FUN_00985040(unsigned index, unsigned amount);
};

// Removes a range of 2-byte elements, shifting the tail down.
// FUNCTION: 0x00985040
void Buffer::FUN_00985040(unsigned index, unsigned amount)
{
    if (index < count) {
        if (index + amount >= count) {
            count = index;
            return;
        }
        memmove(data + index, data + index + amount,
                (count - index - amount) * 2);
        count -= amount;
    }
}

