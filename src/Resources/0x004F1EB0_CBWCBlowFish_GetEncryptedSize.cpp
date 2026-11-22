#include "CBWCBlowFish/Block.h"  // verified class header (tools/adopt.py)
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
