void* __fastcall FUN_004311F0(char*, void*, const char*);
__forceinline void initialize(char* data, void* reg, const char* text) {
    *(int*)data = 2; data[4] = 0; data[0x84] = 0; data[0xa4] = 0; data[0x4a4] = 0;
    FUN_004311F0(data, reg, text);
}
// Initializes the object and copies its text argument.
// FUNCTION: 0x004321C0
void* __fastcall FUN_004321C0(char* self, void* reg, int a, const char* b, unsigned char c, int d) {
    *(int*)self = 4;
    initialize(self + 4, reg, b);
    int last = *(volatile int*)&d;
    int first = a;
    unsigned char flag = c;
    *(volatile int*)(self + 0x4b8) = last;
    *(volatile char*)(self + 0x4b0) = 0;
    *(volatile int*)(self + 0x4ac) = first;
    *(volatile char*)(self + 0x4b4) = flag;
    return self;
}
