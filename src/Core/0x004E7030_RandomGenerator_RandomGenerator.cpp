// Candidate for 0x004E7030 RandomGenerator::~RandomGenerator.

class ECMemory {
public:
    static void operator_delete(void* p);
};

class RandomGenerator {
public:
    char pad0[0x64];
    void* entropyBuffer;
    unsigned short entropyFill;
    char pad1[0x90 - 0x66];
    unsigned int tickCount;

    ~RandomGenerator();
};

// FUNCTION: 0x004E7030
RandomGenerator::~RandomGenerator()
{
    if (entropyBuffer != 0) {
        ECMemory::operator_delete(entropyBuffer);
        entropyBuffer = 0;
    }
}
