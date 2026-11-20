struct Arguments { int a, b; volatile int c; int d, e, f; };
typedef struct {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(int, Arguments*, int, int);
} Interface;
__forceinline Arguments* init(Arguments* p, int b) {
    p->c = 0; p->a = 0; p->b = 0; p->d = 0; p->e = 0; p->f = 0; p->c = b; return p;
}
// Builds an argument block and forwards it through virtual slot 2.
// FUNCTION: 0x00424EC0
void __fastcall FUN_00424EC0(Interface* self, void*, int a, int b, int c, int d) {
    Arguments args;
    self->slot2(a, init(&args, b), c, d);
}
