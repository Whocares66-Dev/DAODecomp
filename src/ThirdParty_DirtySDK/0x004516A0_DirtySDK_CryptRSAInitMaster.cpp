#include <string.h>
namespace DirtySDK {
unsigned int NetTick();
struct CryptRSAState { int size; int unk4; unsigned char data[1]; };
// FUNCTION: 0x004516A0
void CryptRSAInitMaster(CryptRSAState* state, const void* secret, int length) {
    unsigned int seed = NetTick();
    int i;
    for (i = 0; i < state->size; ++i)
        state->data[i] = (seed & (1 << (i & 31))) != 0;
    for (i = 0; i < state->size; ++i) {
        unsigned char value = state->data[i];
        do {
            seed = (seed + 1) * 0x10dcd;
            value ^= (unsigned char)seed;
        } while (!value);
        state->data[i] = value;
    }
    int offset = state->size - length;
    state->data[0] = 0;
    state->data[1] = 2;
    state->data[offset - 1] = 0;
    memcpy(state->data + offset, secret, length);
}
}

