class GLock { public: void Lock(); void Unlock(); };
typedef struct { void FUN_0091D0D0(int*, int*); } Collection1;
typedef struct { void FUN_0091BAD0(void*); } Collection2;

// Updates two collections under the conditional lock.
// FUNCTION: 0x0091D640
void __fastcall FUN_0091D640(char* self, void*, int* a, int b, int* c)
{
    char* locked = 0;
    if (*(int*)(self + 0x70) < 2) {
        locked = self;
        ((GLock*)(self + 0xc4))->Lock();
    }
    ((Collection1*)(self + 0xdc))->FUN_0091D0D0(a, c);
    struct { int* b; int* a; } pair = { &b, a };
    ((Collection2*)(self + 0xe0))->FUN_0091BAD0(&pair);
    if (locked) ((GLock*)(locked + 0xc4))->Unlock();
}
