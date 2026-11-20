struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
struct Value { Ref* ref; int unk4, unk8; };
struct Args { int a, b; Value value; };
typedef struct {
 void FUN_00927730(Args*);
 void FUN_009282A0(int, int, Value*);
} Context;
// Copies a value into an argument record and forwards it.
// FUNCTION: 0x009282A0
void Context::FUN_009282A0(int a, int b, Value* value) {
 Args args;
 args.a = a;
 args.b = b;
 if (value->ref) value->ref->unk8->add(value->ref);
 args.value = *value;
 FUN_00927730(&args);
 if (args.value.ref) args.value.ref->unk8->release(args.value.ref, 0);
}


