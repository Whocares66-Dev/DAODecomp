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
    int EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    void LoadBlock(unsigned char* src, void* block);
    void EncryptBlock(void* block);
    void StoreBlock(void* block, unsigned char* end);
    State state;
};

__declspec(noinline) void CBWCBlowFish::EncryptBlock(void* block)
{
    unsigned int* w = (unsigned int*)block;
    unsigned int t = w[0] ^ (unsigned int)state.data[0];
    state.data[1] = (int)(t * 3u);
    w[0] = t;
    w[1] = w[1] + t * 3u;
}

// FUNCTION: 0x004F21F0
int CBWCBlowFish::EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status)
{
    unsigned int count;
    if ((length & 7) == 0) {
        Block block(0, 0);
        *doneLength = 0;
        if (length >= 8) {
            count = length >> 3;
            do {
                LoadBlock((unsigned char*)data, &block);
                EncryptBlock(&block);
                data = (unsigned char*)data + 8;
                StoreBlock(&block, (unsigned char*)data);
                *doneLength = *doneLength + 8;
                count = count - 1;
            } while (count != 0);
        }
        return 1;
    }
    *status = 3;
    return 0;
}
