struct Arg;
struct Object;
struct Dispatch { void (__fastcall *retain)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; Dispatch* unk8; void FUN_0097B5D0(Arg*); };
struct Inner { Object* ToOuter(); };
struct State { Object* unk0; Object* unk4; unsigned char unk8; };
struct GASValue { GASValue* FUN_00983020(State*, unsigned); };
struct Context { int unk0, unk4; Inner* unk8; int unkc, unk10, unk14; unsigned unk18; char* FUN_00983430(unsigned); };

void __fastcall FUN_00980BF0(State*);
// Obtains an object and forwards a value from the context to it.
// FUNCTION: 0x009660E0
void FUN_009660E0(Context* context) {
    Object* object = context->unk8->ToOuter();
    if (object) object->unk8->retain(object);
    State state;
    ((GASValue*)context->FUN_00983430(0))->FUN_00983020(&state, context->unk18);
    object->FUN_0097B5D0(state.unk0 ? (Arg*)((char*)state.unk0 + 0x10) : 0);
    FUN_00980BF0(&state);
    if (object) object->unk8->release(object, 0);
}

