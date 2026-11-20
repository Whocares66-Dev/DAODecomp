struct FeslStorage {
    char* begin;
    char* end;
    FeslStorage* FUN_0042A250(char*, char*);
};
struct Owner {
    char pad[0x3c];
    Owner* FUN_0043C190(const int*);
};
struct Tail {
    char pad[0x10];
    void FUN_0043FD80(const int*);
};
// FUNCTION: 0x00440AD0
int* FUN_00440AD0(int* a, int* b, int* c) {
    if (b != a) {
        int* q = c + 0x13;
        int* p = b + 0x13;
        do {
            b = b + -0x19;
            c = c + -0x19;
            p = p + -0x19;
            q = q + -0x19;
            if (b != c) ((FeslStorage*)c)->FUN_0042A250((char*)*b, (char*)p[-0x12]);
            ((Owner*)(q - 0xf))->FUN_0043C190(p - 0xf);
            q[0] = p[0];
            ((Tail*)(q + 1))->FUN_0043FD80(p + 1);
            *((char*)q + 0x14) = *((char*)p + 0x14);
        } while (b != a);
    }
    return c;
}
