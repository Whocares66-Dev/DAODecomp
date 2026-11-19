#include <string.h>

class MD5 {
public:
    void Init();

    unsigned int count[2];
    unsigned int state[4];
    int buffer[32];
    unsigned int digest[4];
};

// FUNCTION: 0x004E37B0
void MD5::Init()
{
    count[1] = 0;
    count[0] = 0;
    state[0] = 0x67452301;
    state[1] = 0xefcdab89;
    state[2] = 0x98badcfe;
    state[3] = 0x10325476;
    memset(buffer, 0, 0x80);
    memset(digest, 0, 16);
}
