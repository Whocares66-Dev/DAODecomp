struct GASValue;
struct State { void* unk0; void* unk4; unsigned char unk8; };
void __fastcall FUN_00980BF0(State*);
struct Object;
struct Dispatch { void (__thiscall *retain)(Object*); };
struct Interface { void* unk0; void* unk4; int (__thiscall *type)(Interface**); void* pad[11]; GASValue* (__thiscall *value)(Interface**, State*); };
struct Object { int unk0; int unk4; Dispatch* unk8; int unkC; Interface* unk10; };
struct GASValue {
    unsigned char unk0;
    char pad1[3];
    int unk4;
    void FUN_00980E00(const GASValue*, unsigned char);
    GASValue* FUN_00982B90(Object*);
};
// Initializes a value from an object, extracting its value when its type is 23.
// FUNCTION: 0x00982B90
GASValue* GASValue::FUN_00982B90(Object* object) {
    if (object && object->unk10->type(&object->unk10) == 23) {
        unk0 = 8;
        State state;
        ((GASValue*)&unk4)->FUN_00980E00(object->unk10->value(&object->unk10, &state), 0);
        FUN_00980BF0(&state);
    } else {
        unk0 = 6;
        unk4 = (int)object;
        if (object) object->unk8->retain(object);
    }
    return this;
}




