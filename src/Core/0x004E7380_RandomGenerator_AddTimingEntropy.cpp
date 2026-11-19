#include <windows.h>
#include <stddef.h>

class RandomGenerator {
public:
    char pad0[0x10];
    unsigned int mask[4];
    char pad1[0x50];
    unsigned int counters[8];

    unsigned int Next();
    void AddEntropy(void* data, size_t count);
    void AddTimingEntropy();
};

// FUNCTION: 0x004E7380
void RandomGenerator::AddTimingEntropy()
{
    LARGE_INTEGER local_8;
    QueryPerformanceCounter(&local_8);
    unsigned int r = Next();
    switch (r & 3) {
    case 0:
    {
        unsigned int c = counters[0] - local_8.LowPart;
        AddEntropy(&c, 4);
        counters[0] = local_8.LowPart;
        counters[1] = local_8.HighPart;
        return;
    }
    case 1:
    {
        unsigned int c = counters[2] - local_8.LowPart;
        AddEntropy(&c, 4);
        counters[2] = local_8.LowPart;
        counters[3] = local_8.HighPart;
        return;
    }
    case 2:
    {
        unsigned int c = (unsigned short)((unsigned short)counters[4] - (unsigned short)local_8.LowPart);
        AddEntropy(&c, 2);
        counters[4] = local_8.LowPart;
        counters[5] = local_8.HighPart;
        return;
    }
    case 3:
    {
        unsigned char c = (unsigned char)((unsigned char)counters[6] - (unsigned char)local_8.LowPart);
        AddEntropy(&c, 1);
        counters[6] = local_8.LowPart;
        counters[7] = local_8.HighPart;
        return;
    }
    }
}
