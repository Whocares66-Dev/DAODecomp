#include "CBWCBlowFish.h"
#include <string.h>

// FUNCTION: 0x004F1DF0
int CBWCBlowFish::SetState(void* data, unsigned int length)
{
    if (length == 0x1058) {
        memcpy(&state, data, 0x1058);
        return true;
    }
    return false;
}

// FUNCTION: 0x004F1E20
int CBWCBlowFish::GetStateSize(unsigned int* out)
{
    *out = 0x1058;
    return 1;
}

// FUNCTION: 0x004F1E40
int CBWCBlowFish::GetState(void* dest)
{
    memcpy(dest, &state, sizeof(state));
    return 1;
}

// FUNCTION: 0x004F1E60
void CBWCBlowFish::LoadBlock(unsigned char* src, void* block)
{
    char cVar2;
    unsigned int* w = (unsigned int*)block;
    *w = 0;
    cVar2 = 4;
    do {
        cVar2 = cVar2 + -1;
        *w = *src++ | (*w << 8);
    } while (cVar2 != 0);
    w[1] = 0;
    cVar2 = 4;
    do {
        cVar2 = cVar2 + -1;
        w[1] = *src++ | (w[1] << 8);
    } while (cVar2 != 0);
}

// FUNCTION: 0x004F1EE0
int CBWCBlowFish::GetDecryptedSize(unsigned int size, unsigned int* out)
{
    if ((size & 7) != 0) {
        return 0;
    }
    *out = size;
    return 1;
}
