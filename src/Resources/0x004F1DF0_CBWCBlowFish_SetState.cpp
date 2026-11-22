#include <string.h>

// The Block header uses the cipher's class name as a namespace.
namespace BlowFishTypes {
#include "CBWCBlowFish/Block.h"
}

class CBWCBase {
public:
};

class CBWCBlowFish : public CBWCBase {
public:
    typedef BlowFishTypes::CBWCBlowFish::Block Block;
    class State {
    public:
        int data[0x1050 / 4];
        State(Block b = Block(0, 0));
    };
    CBWCBlowFish();
    virtual bool SetKey(void* key, unsigned int keyLength, unsigned char* status);
    virtual int SetState(void* data, unsigned int length);
    virtual bool GetStateSize(unsigned int* out);
    virtual bool GetState(void* dest);
    virtual bool EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Encrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);
    virtual bool DecryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Decrypt(void* source, unsigned int length, void* destination, unsigned int* doneLength, unsigned char* status);
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual bool GetDecryptedSize(unsigned int size, unsigned int* out);
    State state;
};

// FUNCTION: 0x004F1DF0
int CBWCBlowFish::SetState(void* data, unsigned int length)
{
    if (length == 0x1058) {
        memcpy(&state, data, 0x1058);
        return true;
    }
    return false;
}
