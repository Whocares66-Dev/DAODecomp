// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR
#include <stdio.h>
#include <string.h>
#include <Fesl/Allocator.h>
#include <DirtySDK/TagField.h>

extern Fesl::Allocator* DAT_00c1d9e0;
extern int __cdecl FUN_0041FEB0(char*, int, char*);

static const char s_hexHi[256] = {
    '0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0',
    '1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1',
    '2','2','2','2','2','2','2','2','2','2','2','2','2','2','2','2',
    '3','3','3','3','3','3','3','3','3','3','3','3','3','3','3','3',
    '4','4','4','4','4','4','4','4','4','4','4','4','4','4','4','4',
    '5','5','5','5','5','5','5','5','5','5','5','5','5','5','5','5',
    '6','6','6','6','6','6','6','6','6','6','6','6','6','6','6','6',
    '7','7','7','7','7','7','7','7','7','7','7','7','7','7','7','7',
    '8','8','8','8','8','8','8','8','8','8','8','8','8','8','8','8',
    '9','9','9','9','9','9','9','9','9','9','9','9','9','9','9','9',
    'a','a','a','a','a','a','a','a','a','a','a','a','a','a','a','a',
    'b','b','b','b','b','b','b','b','b','b','b','b','b','b','b','b',
    'c','c','c','c','c','c','c','c','c','c','c','c','c','c','c','c',
    'd','d','d','d','d','d','d','d','d','d','d','d','d','d','d','d',
    'e','e','e','e','e','e','e','e','e','e','e','e','e','e','e','e',
    'f','f','f','f','f','f','f','f','f','f','f','f','f','f','f','f'
};

static const char s_hexLo[256] = {
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f',
    '0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f'
};

static int FUN_00420170(char* dst, int dstSize, const char* key, const char* val, int valSize)
{
    if (!DAT_00c1d9e0)
        printf("no FESL allocator defined\n");
    char* tmp = (char*)DAT_00c1d9e0->vf07_Allocate(valSize + 0x200, 2);
    if (!val) {
        DirtySDK::TagFieldDelete((unsigned char*)dst, (const unsigned char*)key);
        return 0;
    }
    char* p = tmp;
    if (!key) {
        *dst = '\0';
    } else {
        while (*key) {
            *p++ = *key++;
        }
        *p++ = '=';
    }
    int rem = (tmp - p) + 4;
    const char* s = val;
    while (*s && *s != ' ')
        s++;
    if (*s == ' ') {
        *p++ = '"';
        rem--;
    }
    while (*val) {
        if ((unsigned)rem == 0)
            return -1;
        unsigned char c = (unsigned char)*val;
        if (c < 0x20 || c == 0x7f || c == '=' || c == '"' || c == ':' || c == '%' || c == '^') {
            if ((unsigned)rem >= 3) {
                *p++ = '%';
                *p++ = s_hexHi[c];
                *p++ = s_hexLo[c];
            }
            rem -= 3;
        } else {
            *p++ = c;
            rem--;
        }
        val++;
    }
    if ((unsigned)rem == 0)
        return -1;
    if (*s == ' ')
        *p++ = '"';
    *p = '\0';
    int res = FUN_0041FEB0(dst, dstSize, tmp);
    if (!DAT_00c1d9e0)
        printf("no FESL allocator defined\n");
    DAT_00c1d9e0->vf08_Free(tmp, 2);
    return res;
}

struct FeslConfig {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual unsigned int GetBlockSize();
};

struct FeslEnv {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual FeslConfig* GetConfig();
};

extern FeslEnv* DAT_00c1da08;

struct FeslBlock {
    int unk0;
    int unk4;
};

struct FeslBuffer {
    int pad0[3];
    char* buf;       // +0x0c
    int bufSize;     // +0x10
    int used;        // +0x14
    int pad18[2];
    int err;         // +0x20
    int pad24[3];
    int flag30;      // +0x30
    FeslBlock* cur;  // +0x34
    int flag38;      // +0x38

    int FUN_004244D0(unsigned int a, const char* b);
    unsigned int FUN_0041F9C0(unsigned int offset, unsigned int size);
    void FUN_0041FA20(unsigned int size);
    void FUN_0041FB30();
    void FUN_004248C0(const char* key, const char* val, int valSize);
};

// Appends a key=value tag field, growing the buffer chain as needed.
// FUNCTION: 0x004248C0
void FeslBuffer::FUN_004248C0(const char* key, const char* val, int valSize)
{
    if (flag30 == 0 && flag38 != 0) {
        int written = FUN_00420170(buf, bufSize, key, val, valSize);
        if (written < 0) {
            err = -100;
            return;
        }
        used = written;
        return;
    }
    unsigned int need = (unsigned int)strlen(key) + valSize + 0x20;
    int off = FUN_004244D0(need, key);
    int written = FUN_00420170(buf, bufSize, key, val, valSize);
    if (written < 0) {
        need = FUN_0041F9C0(off, need);
        while (written < 0) {
            FUN_0041FA20(need);
            written = FUN_00420170(buf, bufSize, key, val, valSize);
            if (written < 0) {
                FUN_0041FB30();
                need += DAT_00c1da08->GetConfig()->GetBlockSize();
            }
        }
    }
    used += written;
    cur->unk4 += written;
}
