class CBWCBlowFish {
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
    unsigned int F(unsigned int word);
    void EncryptBlock(void* block);
    State state;
};

__declspec(noinline) unsigned char __stdcall FUN_004E2060(unsigned int v)
{
    return (unsigned char)v;
}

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

// FUNCTION: 0x004F1F60
void CBWCBlowFish::EncryptBlock(void* block)
{
    unsigned int* b = (unsigned int*)block;
    unsigned int edi = (unsigned int)state.data[5] ^ b[0];
    unsigned int esi = F(edi) ^ (unsigned int)state.data[6] ^ b[1];
    edi ^= F(esi) ^ (unsigned int)state.data[7];
    esi ^= F(edi) ^ (unsigned int)state.data[8];
    edi ^= F(esi) ^ (unsigned int)state.data[9];
    esi ^= F(edi) ^ (unsigned int)state.data[10];
    edi ^= F(esi) ^ (unsigned int)state.data[11];
    esi ^= F(edi) ^ (unsigned int)state.data[12];
    edi ^= F(esi) ^ (unsigned int)state.data[13];
    esi ^= F(edi) ^ (unsigned int)state.data[14];
    edi ^= F(esi) ^ (unsigned int)state.data[15];
    esi ^= F(edi) ^ (unsigned int)state.data[16];
    edi ^= F(esi) ^ (unsigned int)state.data[17];
    esi ^= F(edi) ^ (unsigned int)state.data[18];
    edi ^= F(esi) ^ (unsigned int)state.data[19];
    esi ^= F(edi) ^ (unsigned int)state.data[20];
    edi ^= F(esi) ^ (unsigned int)state.data[21];
    b[0] = (unsigned int)state.data[22] ^ esi;
    b[1] = edi;
}
