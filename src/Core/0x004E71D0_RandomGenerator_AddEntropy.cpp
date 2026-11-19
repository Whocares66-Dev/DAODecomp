#include <string.h>

class RandomGenerator {
public:
    char pad0[0x64];
    void* entropyBuffer;
    unsigned short entropyFill;
    char pad1[0x90 - 0x66];
    unsigned int tickCount;

    void AddEntropy(void* data, size_t count);
};

// FUNCTION: 0x004E71D0
void RandomGenerator::AddEntropy(void* data, size_t count)
{
    if ((int)(entropyFill + count) < 0x80) {
        memcpy((char*)entropyBuffer + entropyFill, data, count);
        entropyFill = (unsigned short)(entropyFill + count);
        return;
    }
    memcpy((char*)entropyBuffer + entropyFill, data, 0x80 - entropyFill);
    memcpy(entropyBuffer, (char*)data + (0x80 - entropyFill), entropyFill + count - 0x80);
    entropyFill = (unsigned short)(entropyFill + count - 0x80);
}
