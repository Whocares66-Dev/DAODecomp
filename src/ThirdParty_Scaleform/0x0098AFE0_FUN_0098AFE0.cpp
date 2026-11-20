struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
struct Args { int a, b; Ref* ref; };
void __fastcall FUN_0098A5B0(void*, Args*, Args*);
// Copies two arguments and retains a reference around the forwarded call.
// FUNCTION: 0x0098AFE0
void __fastcall FUN_0098AFE0(void* self, void*, int a, int b, Ref** p) {
    Args args;
    args.a = a;
    args.b = b;
    if (*p) (*p)->unk8->add(*p);
    args.ref = *p;
    FUN_0098A5B0(self, &args, &args);
    if (args.ref) args.ref->unk8->release(args.ref, 0);
}




