void* operator_new(unsigned int size);

class Physics {
public:
    static void* __cdecl CopyNamedDesc(void* __restrict dst, const void* src);
};

// FUNCTION: 0x008378A0
void* __cdecl Physics::CopyNamedDesc(void* __restrict dst, const void* src)
{
    int* d = (int*)dst;
    const int* s = (const int*)src;
    d[0] = s[0];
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
    const char* str = (const char*)s[15];
    int t13 = s[13];
    int t14 = s[14];
    d[14] = 0;
    d[16] = 0;
    d[13] = t13;
    d[15] = t14;
    if (str != 0) {
        const char* p = str + 1;
        char c2;
        do {
            c2 = *str;
            ++str;
        } while (c2 != 0);
        char* buf = (char*)operator_new((unsigned int)(str - p + 1));
        d[16] = (int)buf;
        if (buf != 0) {
            const char* q = (const char*)s[15];
            char* o = buf;
            do {
                c2 = *q;
                *o = c2;
                ++q;
                ++o;
            } while (c2 != 0);
        }
    } else {
        *(volatile int*)&d[16] = 0;
    }
    return d;
}
