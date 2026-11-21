// Candidate for 0x004E7250 RandomGenerator::GenerateEntropyString.

namespace std {
class wstring {
public:
    int unk0;
    wchar_t buffer[8];
    unsigned size;
    unsigned capacity;
    wstring(const char* text);
    ~wstring();
};
}

class ECMemory {
public:
    static void operator_delete(void* p) throw();
};

void* operator_new(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

class RandomGenerator {
public:
    char pad0[0x64];
    void* entropyBuffer;

    unsigned int Next();
    unsigned int NextRange(unsigned int range) { return Next() % range; }
    void AddEntropy(void* data, unsigned int count);
    std::wstring GenerateEntropyString(unsigned short count16);
};

// FUNCTION: 0x004E7250
std::wstring RandomGenerator::GenerateEntropyString(unsigned short count)
{
    unsigned short count16 = count;
    unsigned short blocks = (unsigned short)(0x80 / (int)count);
    unsigned short rem = (unsigned short)(0x80 % (int)count);
    char* text = (char*)operator_new(count + 1);
    memcpy(text, entropyBuffer, count);
    for (unsigned short b = 1; b < blocks; ++b) {
        for (unsigned short i = 0; i < count16; ++i) {
            text[i] ^= ((char*)entropyBuffer)[b * count + i];
        }
    }
    if (rem > 0) {
        for (unsigned short i = 0; i < rem; ++i) {
            text[i] ^= ((char*)entropyBuffer)[blocks * count + i];
        }
    }
    for (unsigned short i = 0; i < count16; ++i) {
        if (text[i] == 0)
            text[i] = (char)(NextRange(250) + 1);
    }
    text[count] = 0;
    AddEntropy(text, count);
    std::wstring r(text);
    ECMemory::operator_delete(text);
    return r;
}
