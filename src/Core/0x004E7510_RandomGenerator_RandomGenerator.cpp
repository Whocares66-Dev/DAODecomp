// Candidate for 0x004E7510 RandomGenerator::RandomGenerator. Check: python tools/daocheck.py <this file>
#include <windows.h>

namespace std {
class wstring {
public:
    int a0;
    wchar_t _Buf[8];
    unsigned len;
    unsigned cap;

    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring substr(unsigned int off, unsigned int count) const;

    unsigned int ReadWord() const {
        return *(const unsigned int*)(cap >= 8 ? *(void* const*)_Buf : (const void*)_Buf);
    }
};
}

class ECMemory {
public:
    static void operator_delete(void* p);
};

void* operator_new(unsigned int size);

class RandomGenerator {
public:
    unsigned int state[4];
    unsigned int mask[4];
    unsigned int rightShift[4];
    unsigned int unk30[4];
    unsigned int leftShiftXor[4];
    unsigned int leftShiftMasked[4];
    unsigned int seeded;
    void* entropyBuffer;
    unsigned short entropyFill;
    char pad1[0x70 - 0x6A];
    unsigned int counters[8];
    unsigned int tickCount;

    RandomGenerator();
    ~RandomGenerator();
    void Seed(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
    std::wstring GenerateEntropyString(unsigned int count);
    void AddSystemEntropy();
};

// FUNCTION: 0x004E7510
RandomGenerator::RandomGenerator()
{
    std::wstring entropy;
    seeded = 0;
    state[0] = 0x1745d12d;
    state[1] = 0x249248ed;
    state[2] = 0x333332f9;
    state[3] = 0x383ef9fa;
    unk30[0] = 0x1f;
    unk30[1] = 0x1d;
    unk30[2] = 0x1c;
    unk30[3] = 0x19;
    leftShiftXor[0] = 6;
    leftShiftXor[1] = 2;
    leftShiftXor[2] = 0xd;
    leftShiftXor[3] = 3;
    leftShiftMasked[0] = 0x14;
    leftShiftMasked[1] = 0xc;
    leftShiftMasked[2] = 7;
    leftShiftMasked[3] = 0xf;
    entropyFill = 0;
    entropyBuffer = operator_new(0x80);
    AddSystemEntropy();
    entropy = GenerateEntropyString(0x10);
    unsigned int w0, w1, w2, w3;
    w0 = entropy.substr(0, 4).ReadWord();
    w1 = entropy.substr(4, 4).ReadWord();
    w2 = entropy.substr(8, 4).ReadWord();
    w3 = entropy.substr(0xc, 4).ReadWord();
    Seed(w0, w1, w2, w3);
    unsigned int t[2];
    QueryPerformanceCounter((LARGE_INTEGER*)t);
    unsigned int lo = t[0];
    unsigned int hi = t[1];
    counters[0] = lo;
    counters[1] = hi;
    counters[2] = lo;
    counters[3] = hi;
    counters[4] = lo;
    counters[5] = hi;
    counters[6] = lo;
    counters[7] = hi;
    tickCount = GetTickCount();
}
