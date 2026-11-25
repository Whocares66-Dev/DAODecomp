#include "CResRef.h"

// FUNCTION: 0x00A29F70
unsigned char CResRef::GetLength() const
{
    unsigned char i = 0;
    do {
        if (data[33][i] == 0) {
            break;
        }
        ++i;
    } while (i < 0x20);
    return i;
}
