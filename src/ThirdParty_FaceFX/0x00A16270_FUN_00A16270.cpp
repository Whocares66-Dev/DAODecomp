struct Elem12
{
    int a, b, c;
    Elem12();
    ~Elem12();
};

typedef void (*ElemFunction)(void*);
void __stdcall __ehvec_ctor(void*, unsigned int, int, ElemFunction, ElemFunction);

void FUN_00A09440(void*) {}

void FUN_00A09450(void*) {}

struct Holder
{
    int a, b, c, d;
    int items[0x1800];
    Holder();
};

// FUNCTION: 0x00A16270
Holder::Holder()
{
    a = 0;
    b = 0;
    c = 0;
    d = 0;
    __ehvec_ctor(&items[0], 0xc, 0x800, FUN_00A09440, FUN_00A09450);
}
