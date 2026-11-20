#include <intrin.h>
struct Buffer { unsigned short* data; unsigned length; };
struct Reader { int pad0[6]; Buffer* buffer; unsigned index; int* Get(int* remaining); };
// Forwards a character-buffer position and remaining count.
// FUNCTION: 0x00985140
int* Reader::Get(int* remaining) {
    if (buffer != 0) {
        unsigned length = buffer->length;
        _ReadWriteBarrier();
        if (index < length) {
            if (remaining != 0) *remaining = length - index;
            return (int*)((char*)buffer->data + index * 2);
        }
    }
    *remaining = 0;
    return 0;
}
