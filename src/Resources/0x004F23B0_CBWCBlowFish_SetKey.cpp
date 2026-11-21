extern "C" void* __cdecl memset(void* dst, int value, unsigned size);
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned size);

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
        unsigned int unk0[4];
        unsigned int p[18];
        unsigned int s[4][256];
        State(Block b = Block(0, 0));
    };
    CBWCBlowFish();
    virtual int SetKey(void* key, unsigned int keyLength, unsigned char* status);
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

    __forceinline void ExpandKey() {
        CBWCBlowFish::Block blk(0, 0);
        unsigned int* q = state.p;
        unsigned int k = 0;
        do {
            EncryptBlock(&blk);
            state.p[k++] = blk.a;
            state.p[k++] = blk.b;
        } while (k < 0x12);
        unsigned int* row = state.s[0];
        unsigned int j = 0;
        do {
            unsigned int* s = row;
            k = 0;
            do {
                EncryptBlock(&blk);
                state.s[j][k++] = blk.a;
                state.s[j][k++] = blk.b;
            } while (k < 0x100);
            row += 0x100;
            ++j;
        } while (j < 4);
    }
    bool InitTables();
    void EncryptBlock(Block* block);
};

// FUNCTION: 0x004F23B0
int CBWCBlowFish::SetKey(void* key, unsigned int keyLength, unsigned char* status)
{
    unsigned char* st = status;
    unsigned int len = keyLength;
    unsigned char buf[0x38];
    if (len - 1 <= 0x37) {
        InitTables();
        memset(buf, 0, 0x38);
        memcpy(buf, key, len);
        unsigned int* p = state.p;
        unsigned char* src = buf;
        unsigned int idx = 0;
        unsigned int r = 0;
        do {
            unsigned int w = 0;
            int i = 4;
            do {
                ++idx;
                --i;
                w = (w << 8) | *src;
                ++src;
                if (idx == len) {
                    idx = 0;
                    src = buf;
                }
            } while (i != 0);
            state.p[r] ^= w;
            ++r;
        } while (r < 0x12);
        ExpandKey();
        return true;
    }
    *st = 2;
    return false;
}
