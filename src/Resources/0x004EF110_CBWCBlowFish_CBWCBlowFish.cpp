class CBWCBase {
public:
};

class CBWCBlowFish : public CBWCBase {
public:
    class Block;
    class State {
    public:
        int data[0x1050 / 4];
        State(Block b);
    };
    CBWCBlowFish();
    virtual bool SetKey(void* key, unsigned int keyLength, unsigned char* status);
    virtual bool SetState(void* data, unsigned int length);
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

// Block.h represents the enclosing class as a namespace. Qualify its
// definition here so Block retains its nested-class identity.
typedef CBWCBlowFish BlowFishOwner;
#define namespace extern "C++"
#define CBWCBlowFish
#define class class BlowFishOwner::
#define public public: Block(const Block&); ~Block() {} public
#include "CBWCBlowFish/Block.h"
#undef public
#undef class
#undef CBWCBlowFish
#undef namespace

// FUNCTION: 0x004EF110
CBWCBlowFish::CBWCBlowFish() : state(Block(0, 0))
{
}
