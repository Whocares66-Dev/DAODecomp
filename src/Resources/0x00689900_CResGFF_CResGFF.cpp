// Candidate for 0x00689900 CResGFF::CResGFF.
#include <string.h>

class Resources {
public:
    Resources(const Resources& other);
};

class CResGFF {
public:
    CResGFF(void* source);
    virtual ~CResGFF();
    int dw[44];
};

// FUNCTION: 0x00689900
CResGFF::CResGFF(void* source)
{
    int* s = (int*)source;
    int* d = (int*)this;
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
    d[16] = s[16];
    d[17] = s[17];
    d[18] = s[18];
    d[19] = s[19];
    d[20] = s[20];
    d[21] = s[21];
    d[22] = s[22];
    d[23] = s[23];
    d[24] = s[24];
    d[25] = s[25];
    memcpy(d + 26, s + 26, 0x41);
    ((Resources*)((char*)this + 0xAC))->Resources::Resources(*(const Resources*)((char*)source + 0xAC));
    d[44] = s[44];
}
