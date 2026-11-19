#include <windows.h>
#include <string.h>

class RandomGenerator {
public:
    char pad0[0x64];
    void* entropyBuffer;
    unsigned short entropyFill;
    char pad1[0x90 - 0x66];
    unsigned int tickCount;

    void AddEntropy(void* data, int size);
    void AddSystemEntropy();
};

// FUNCTION: 0x004E7490
void RandomGenerator::AddSystemEntropy()
{
    LARGE_INTEGER counter;
    SYSTEM_INFO info;
    char buf[0x80];
    memcpy(entropyBuffer, buf, 0x80);
    if (QueryPerformanceCounter(&counter) != 0) {
        AddEntropy(&counter, 8);
    }
    GetSystemInfo(&info);
    AddEntropy(&info, 0x24);
}
