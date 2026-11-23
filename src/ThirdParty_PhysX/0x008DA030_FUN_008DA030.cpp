#include <stdlib.h>

struct BufferState {
    void* buffer;
    void* unk4;
    void* unk8;
    void Clear();
};

// FUNCTION: 0x008DA030
void BufferState::Clear() {
    if (buffer)
        free(buffer);
    unk4 = 0;
    unk8 = 0;
    buffer = 0;
}
