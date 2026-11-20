class CBWCBase {
public:
};

class CBWCBlowFish : public CBWCBase {
public:
    class Block {
    public:
        unsigned int a;
        unsigned int b;
        Block(unsigned int a, unsigned int b);
        Block(const Block& o);
        ~Block() {}
    };
    class State {
    public:
        int data[0x1050 / 4];
        State(Block b = Block(0, 0));
    };
    CBWCBlowFish();
    virtual bool SetKey(void* key, unsigned int keyLength, unsigned char* status);
    virtual bool SetState(void* data, unsigned int length);
    virtual bool GetStateSize(unsigned int* out);
    virtual bool GetState(void* dest);
    virtual bool EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual int Decrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);
    virtual bool DecryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Encrypt(void* source, unsigned int length, void* destination, unsigned int* doneLength, unsigned char* status);
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual bool GetDecryptedSize(unsigned int size, unsigned int* out);
    void LoadBlock(unsigned char* src, void* block);
    void DecryptBlock(void* block);
    void StoreBlock(Block* block, unsigned char* end);
    State state;
};

__declspec(noinline) void CBWCBlowFish::DecryptBlock(void* block)
{
    unsigned int* w = (unsigned int*)block;
    unsigned int t = w[0] ^ (unsigned int)state.data[0];
    state.data[1] = (int)(t * 3u);
    w[0] = t;
    w[1] = w[1] + t * 3u;
}

// FUNCTION: 0x004F2280
int CBWCBlowFish::Decrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status)
{
    if ((length & 7) == 0) {
        unsigned int n;
        Block block(0, 0);
        *outLength = 0;
        if (length >= 8) {
            n = length >> 3;
            do {
                LoadBlock((unsigned char*)src, &block);
                DecryptBlock(&block);
                dest = (char*)dest + 8;
                StoreBlock(&block, (unsigned char*)dest);
                *outLength = *outLength + 8;
                src = (char*)src + 8;
                n = n - 1;
            } while (n != 0);
        }
        return 1;
    }
    *status = 3;
    return 0;
}

