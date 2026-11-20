// Hashes a serialized stream: reads a count, then chunks, h = h*33 ^ byte.
struct Reader {
    int FUN_0095DEE0(unsigned int src, unsigned int* outCount);
    unsigned int FUN_0095E230(unsigned int src, unsigned char* outBuf);
};

struct Owner {
    char pad[0x14];
    Reader reader;
    unsigned int FUN_009D7830(unsigned int src);
};

// FUNCTION: 0x009D7830
unsigned int Owner::FUN_009D7830(unsigned int src)
{
    unsigned int count;
    unsigned char buf[12];
    unsigned int h = 0;
    src += reader.FUN_0095DEE0(src, &count);
    count >>= 1;
    while (count != 0) {
        count--;
        unsigned int n = reader.FUN_0095E230(src, buf);
        src += n;
        for (unsigned int i = 0; i < n; i++)
            h = buf[i] ^ (h * 0x21);
    }
    return h;
}
