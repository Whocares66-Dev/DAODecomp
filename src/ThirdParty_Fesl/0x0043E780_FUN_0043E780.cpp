#include <stdio.h>
#include <string.h>
struct Elem { char data[32]; };

struct FeslAlloc { void FUN_0041CEC0(void*, int) throw(); };
struct FeslVector {
    Elem *first, *last, *end;
    FeslAlloc alloc;
    void FUN_00438ED0(Elem*, Elem*) throw();
    ~FeslVector() throw() { FUN_00438ED0(first, last); if (first) alloc.FUN_0041CEC0(first, (end - first) * 32); }
};
struct FeslData {
    virtual ~FeslData() throw() {}
    FeslVector values;
    char pad14[0x28];
    void FUN_00437580(int, char*);
};
namespace Fesl {
struct FeslDate { virtual ~FeslDate() throw() {} int x,y,z; };
struct FeslDateTime : FeslData {
    char pad3c[0x2c];
    FeslDate dateTime;
    char unk78;
    FeslDateTime() throw();
    virtual ~FeslDateTime() throw() {}
};
}
__int64 FUN_00420BC0(short*, unsigned int);
struct FeslObject {
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    char pad04[0x44];
    void FUN_0043D000(void*);
    int FUN_0043E780(char*, int);
};
// Parses and verifies records separated by at signs.
// FUNCTION: 0x0043E780
int FeslObject::FUN_0043E780(char* data, int size) {
if (*(int*)((char*)this + 0x48) == 3) return -105;
    vf4();
    if (!data) return 0;
    int type; __int64 hash;
    sscanf(data, "%d;%I64d", &type, &hash);
    if (type == 3) {
    char* s = data + 0x80;
    if (FUN_00420BC0((short*)s, strlen(s)) != hash && type == 3) return -703;
    data[size-1] = 0;
    char* p = strstr(s, "@");
    while (p) {
        *p = 0;
        int raw[30];
        Fesl::FeslDateTime* d = (Fesl::FeslDateTime*)raw;
        d->FeslDateTime::FeslDateTime();
        d->FUN_00437580(type, s);
        FUN_0043D000(d);
        s = p + 1;
        p = strstr(s, "@");
        d->FeslDateTime::~FeslDateTime();
    }
    return 0;
    }
    return -716;
}



