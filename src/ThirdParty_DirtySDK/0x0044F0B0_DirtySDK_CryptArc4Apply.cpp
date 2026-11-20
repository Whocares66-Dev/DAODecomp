#include <intrin.h>
namespace DirtySDK {
class CryptArc4State { public: unsigned char table[256]; unsigned char i; unsigned char j; };
// FUNCTION: 0x0044F0B0
void CryptArc4Apply(CryptArc4State* state, unsigned char* data, int length) {
    unsigned int j = state->j;
    unsigned int i = state->i;
    
    while (length > 0) {
        unsigned int next = i + 1;
        i = next & 0xff;
        unsigned int a = state->table[i];
        unsigned int sum = j + a;
        j = sum & 0xff;
        unsigned int b = state->table[j];
        state->table[i] = b;
        state->table[j] = a;
        *data ^= state->table[(a + b) & 0xff];
        --length; ++data;
    }
    state->i = (unsigned char)i;
    state->j = (unsigned char)j;
}
}
