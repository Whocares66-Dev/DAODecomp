#include "CBWCBlowFish/Block.h"  // verified class header (tools/adopt.py)

extern "C" void* __cdecl memset(void* dst, int value, unsigned size);

namespace CBWCBlowFish {



class State {
public:
    Block first;
    Block second;
    int pad10[0x48 / 4];
    int pad58[0x1000 / 4];
    State(Block b);
};

}

class CBWCBase {
public:
};

namespace CBWCBlowFish {

class Cipher : public CBWCBase {
public:
    class State {
    public:
        int data[0x1050 / 4];
        State(Block b = Block(0, 0));
    };
    Cipher();
    virtual bool SetKey(void* key, unsigned int keyLength, unsigned char* status);
    virtual bool SetState(void* data, unsigned int length);
    virtual bool GetStateSize(unsigned int* out);
    virtual bool GetState(void* dest);
    virtual bool EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Encrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);
    virtual bool DecryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Decrypt(void* source, unsigned int length, void* destination, unsigned int* doneLength, unsigned char* status);
    virtual int GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual bool GetDecryptedSize(unsigned int size, unsigned int* out);
    State state;
};

// From src/Resources/0x004EF0B0_CBWCBlowFish_State_State.cpp
// FUNCTION: 0x004EF0B0
CBWCBlowFish::State::State(Block b)
    : first(0, 0), second(0, 0)
{
    memset(pad10, 0, 0x48);
    memset(pad58, 0, 0x1000);
    first = b;
    second = b;
}

// From src/Resources/0x004F1EB0_CBWCBlowFish_GetEncryptedSize.cpp
// FUNCTION: 0x004F1EB0
int Cipher::GetEncryptedSize(unsigned int size, unsigned int* out)
{
    if ((size & 7) != 0) {
        *out = (size & 0xfffffff8) + 8;
        return 1;
    }
    *out = size;
    return 1;
}

}
