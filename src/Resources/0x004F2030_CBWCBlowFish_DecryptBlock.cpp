extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
    virtual bool Encrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);
    virtual bool DecryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Decrypt(void* source, unsigned int length, void* destination, unsigned int* doneLength, unsigned char* status);
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual bool GetDecryptedSize(unsigned int size, unsigned int* out);
    unsigned int F(unsigned int word);
    unsigned int DecryptBlock(void* block);
    State state;
};

// stand-in body for 0x004E2060 (byte extract, ret 4), defined first so the
// compiler knows which registers it clobbers
__declspec(noinline) unsigned char __stdcall FUN_004E2060(unsigned int v)
{
    return (unsigned char)v;
}

// stand-in body for CBWCBlowFish::F (0x004F1F00), matched elsewhere
__declspec(noinline) unsigned int CBWCBlowFish::F(unsigned int word)
{
    int esi;
    unsigned char b;
    b = FUN_004E2060(word >> 16);
    esi = state.data[0x45c / 4 + b];
    b = FUN_004E2060(word >> 24);
    esi += state.data[0x5c / 4 + b];
    b = FUN_004E2060(word >> 8);
    esi ^= state.data[0x85c / 4 + b];
    b = FUN_004E2060(word);
    esi += state.data[0xc5c / 4 + b];
    return esi;
}

// FUNCTION: 0x004F2030
unsigned int CBWCBlowFish::DecryptBlock(void* block)
{
    unsigned int* b = (unsigned int*)block;
    unsigned int L = (unsigned int)state.data[21] ^ b[0];
    unsigned int R = F(L) ^ (unsigned int)state.data[20] ^ b[1];
    L ^= F(R) ^ (unsigned int)state.data[19];
    R ^= F(L) ^ (unsigned int)state.data[18];
    L ^= F(R) ^ (unsigned int)state.data[17];
    R ^= F(L) ^ (unsigned int)state.data[16];
    L ^= F(R) ^ (unsigned int)state.data[15];
    R ^= F(L) ^ (unsigned int)state.data[14];
    L ^= F(R) ^ (unsigned int)state.data[13];
    R ^= F(L) ^ (unsigned int)state.data[12];
    L ^= F(R) ^ (unsigned int)state.data[11];
    R ^= F(L) ^ (unsigned int)state.data[10];
    L ^= F(R) ^ (unsigned int)state.data[9];
    R ^= F(L) ^ (unsigned int)state.data[8];
    L ^= F(R) ^ (unsigned int)state.data[7];
    R ^= F(L) ^ (unsigned int)state.data[6];
    L ^= F(R) ^ (unsigned int)state.data[5];
    _ReadWriteBarrier();
    unsigned int t = state.data[4];
    b[1] = L;
    b[0] = t ^ R;
    return t ^ R;
}


