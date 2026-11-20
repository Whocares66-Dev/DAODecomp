// Candidate for 0x009C06C0 FUN_009C06C0.
struct RefNode { int pad0[3]; int refCount; void FUN_009802B0(); };
struct Holder { int pad0[3]; RefNode* node; };
struct Arg4 { Holder* FUN_0097DC20(); };

struct Target { int pad[13]; void FUN_009C0300(int a, int b, int c, RefNode** p, int d, int e); };
struct Sec { void Call(int a, int b, int c, Arg4* d); };

#define TGT (reinterpret_cast<Target*>(reinterpret_cast<char*>(this) - 0x34))

// Forwards a call to FUN_009C0300 with constant 0x5d, wrapping the argument's node in a ref pointer.
// FUNCTION: 0x009C06C0
void Sec::Call(int a, int b, int c, Arg4* d)
{
    if (d) {
        RefNode* r = d->FUN_0097DC20()->node;
        r->refCount++;
        RefNode* tmp = r;
        TGT->FUN_009C0300(a, b, 0x5d, &tmp, c, 0);
        if (--r->refCount == 0)
            r->FUN_009802B0();
    } else {
        TGT->FUN_009C0300(a, b, 0x5d, 0, c, 0);
    }
}
