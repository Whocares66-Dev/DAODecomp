class MD5 {
public:
    void Init();
    void Transform(unsigned int* state, unsigned int* x);
    void Update(unsigned char* input, unsigned int inputLen);
    void Final();

    unsigned int count[2];
    unsigned int state[4];
    int buffer[32];
    unsigned int digest[4];
};

// FUNCTION: 0x004E4060
void MD5::Final()
{
    static const unsigned char s_padding[0x40] = { 0x80 };
    unsigned int x[16];
    x[14] = count[0];
    x[15] = count[1];
    int index = (int)((count[0] >> 3) & 0x3f);
    Update((unsigned char*)s_padding, index < 0x38 ? 0x38 - index : 0x78 - index);
    unsigned int i = 0;
    unsigned char* q = (unsigned char*)buffer + 2;
    do {
        x[i] = (unsigned int)q[-2] | ((unsigned int)q[-1] << 8) |
               ((unsigned int)q[0] << 16) | ((unsigned int)q[1] << 24);
        x[i + 1] = (unsigned int)q[2] | ((unsigned int)q[3] << 8) |
                   ((unsigned int)q[4] << 16) | ((unsigned int)q[5] << 24);
        q += 8;
        i += 2;
    } while (i < 14);
    Transform(state, x);
    unsigned char* d = (unsigned char*)digest;
    unsigned char* s2 = (unsigned char*)state;
    d[0] = s2[0];
    unsigned char* self = (unsigned char*)this;
    d[1] = self[9];
    d[2] = self[10];
    d[3] = self[11];
    d[4] = self[12];
    d[5] = self[13];
    d[6] = self[14];
    d[7] = self[15];
    d[8] = self[16];
    d[9] = self[17];
    d[10] = self[18];
    d[11] = self[19];
    d[12] = self[20];
    d[13] = self[21];
    d[14] = self[22];
    d[15] = self[23];
}
