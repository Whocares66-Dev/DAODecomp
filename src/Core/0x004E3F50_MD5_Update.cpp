class MD5 {
public:
    void Init();
    void Transform(unsigned int* state, unsigned int* x);
    void Update(unsigned char* input, unsigned int inputLen);

    unsigned int count[2];
    unsigned int state[4];
    int buffer[32];
    unsigned int digest[4];
};

// FUNCTION: 0x004E3F50
void MD5::Update(unsigned char* input, unsigned int inputLen)
{
    unsigned int index = (count[0] >> 3) & 0x3f;
    unsigned int newCount = count[0] + (inputLen << 3);
    if (newCount < count[0]) {
        count[1]++;
    }
    count[1] += inputLen >> 29;
    count[0] = newCount;
    if (inputLen == 0) {
        return;
    }
    unsigned char* buf = (unsigned char*)buffer;
    while (inputLen != 0) {
        buf[index] = *input;
        index++;
        inputLen--;
        input++;
        if (index == 64) {
            unsigned int x[16];
            unsigned int j = 0;
            for (unsigned int i = 0; i < 16; i++) {
                x[i] = (unsigned int)buf[j] | ((unsigned int)buf[j + 1] << 8) |
                       ((unsigned int)buf[j + 2] << 16) | ((unsigned int)buf[j + 3] << 24);
                j += 4;
            }
            Transform(state, x);
            index = 0;
        }
    }
}
