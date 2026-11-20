#include <string.h>

namespace DirtySDK {
// FUNCTION: 0x0044ED70
int ProtoAriesGetSecureState(const unsigned int* key, unsigned int* keyOut, unsigned int* ticketOut) {
    if (keyOut) memcpy(keyOut, key, 0x20);
    if (ticketOut) memcpy(ticketOut, key + 8, 0x34);
    return 1;
}
}
