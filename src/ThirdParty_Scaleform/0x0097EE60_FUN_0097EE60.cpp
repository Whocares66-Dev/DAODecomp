struct GFxASCharacter;
class GASStringContext;
class GASString;
struct Handler
{
    char pad0[8];
    struct Lock
    {
        void(__thiscall *LockIt)(Handler *);
        void(__fastcall *UnlockIt)(Handler *, int);
    } *lock;
    char padC[4];
    struct Interface
    {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual bool f8(void *, unsigned *);
    } iface;
};
struct GFxASCharacter
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c();
    virtual void f90();
    virtual void f94();
    virtual void f98();
    virtual void f9c();
    virtual void fa0();
    virtual void fa4();
    virtual void fa8();
    virtual void fac();
    virtual void fb0();
    virtual void fb4();
    virtual void fb8();
    virtual void fbc();
    virtual void fc0();
    virtual void fc4();
    virtual void fc8();
    virtual void fcc();
    virtual void fd0();
    virtual void fd4();
    virtual Handler *fd8();
    virtual void fdc();
    virtual void fe0();
    virtual void fe4();
    virtual void fe8();
    virtual unsigned fec();
    char pad4[0x88];
    unsigned short unk8C;
    int FUN_0097ED00(unsigned *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
};
bool __cdecl FUN_0097BA20(unsigned *, int);
// Handles a character property and delegates to its associated handler.
// FUNCTION: 0x0097EE60
bool GFxASCharacter::DeleteMember(GASStringContext *psc, const GASString &name)
{
    void *a = psc;
    unsigned *b = (unsigned *)&name;

    if (FUN_0097BA20(b, 0))
    {
        GFxASCharacter *character = (GFxASCharacter *)((char *)this - 0x6c);
        int i = character->FUN_0097ED00(b);
        if (i != -1 && i <= 31 && ((1 << i) & character->fec()))
        {
            if (i == 31)
            {
                character->unk8C &= 0xf9ff;
                return true;
            }
            return false;
        }
    }
    Handler *h = ((GFxASCharacter *)((char *)this - 0x6c))->fd8();
    if (h)
    {
        h->lock->LockIt(h);
        if (h->iface.f8(a, b))
        {
            h->lock->UnlockIt(h, 0);
            return true;
        }
        h->lock->UnlockIt(h, 0);
    }
    return false;
}
