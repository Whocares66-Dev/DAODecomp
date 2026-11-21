extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef void (__thiscall *Callback)(void*);

void __fastcall FUN_00433210(int*, void*, Callback);
void __fastcall FUN_00432080(void*, void*);

struct State {
    int state;
    int unk14;
    char text[1];
};

struct Inner {
    char pad0[0x10];
    State state;
};

struct Target {
    char pad0[0x30];
    int list[16];
    int* other;
    char pad74[8];
    Inner* inner;
    char pad80[0x84];
    char text[0x26];
    char flag;
};

struct Data {
    int kind;
    char a[0x80];
    char b[0x20];
    char c[0x400];
    unsigned char flag;
};

struct Fn {
    int unk0;
    Target* target;
    char pad8[0x4b0];
    int unk4b8;

    bool Run(unsigned int);
    void FUN_00435360(const char*, const char*, const char*, unsigned char, const char*);
    void FUN_00435DE0(Data*);
};

// Submits the saved text or a kind-2 result, or invokes the pending callbacks.
// FUNCTION: 0x00435DE0
void Fn::FUN_00435DE0(Data* arg)
{
    Target* t = target;
    unk4b8 = 0;
    State* i = &t->inner->state;
    if (!t->flag) {
        if (i->text[0]) {
            FUN_00435360(0, 0, i->text, 1, t->text[0] ? t->text : 0);
            return;
        }
        if (i->state == 0 || i->state == 1) {
            Run(-220);
            return;
        }
    }

    if (!arg) {
        int* p = t->other ? t->other : t->list;
        FUN_00433210(p, t, (Callback)FUN_00432080);
        return;
    }

    Data* d = (Data*)((unsigned)arg & ((unsigned)(arg->kind != 2) - 1));
    unsigned int ch = (unsigned char)t->text[0];
    FUN_00435360(d->a, d->b, d->c, d->flag, (unsigned char)ch ? t->text : 0);
}

