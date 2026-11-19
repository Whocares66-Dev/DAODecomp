#include <string.h>

void __cdecl operator_delete(void* p);

struct StrTemp {
    int unk0;
    unsigned char* ptr;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned int cap;
};

class WString {
public:
    int pad0[5];
    unsigned int length;
    StrTemp* FUN_004C3AE0(StrTemp* out);
};

class MD5 {
public:
    void Init();
    void Update(unsigned char* input, unsigned int inputLen);
    void Final();
    void HashString(WString* s, unsigned char* out);

    unsigned int count[2];
    unsigned int state[4];
    int buffer[32];
    unsigned int digest[4];
};

// FUNCTION: 0x004E41A0
void MD5::HashString(WString* s, unsigned char* out)
{
    Init();
    StrTemp tmp;
    unsigned int len;
    StrTemp* r = s->FUN_004C3AE0(&tmp);
    len = s->length;
    unsigned char* data;
    if (r->cap >= 0x10) {
        data = r->ptr;
    } else {
        data = (unsigned char*)&r->ptr;
    }
    Update(data, len);
    if (tmp.cap >= 0x10) {
        unsigned char* p = tmp.ptr;
        operator_delete(p);
    }
    Final();
    for (unsigned int i = 0; i < 16; i++) {
        out[i] = ((unsigned char*)digest)[i];
    }
}
