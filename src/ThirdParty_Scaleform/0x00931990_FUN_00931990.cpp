#pragma pack(push, 1)
struct Value { unsigned char kind; char pad[3]; double value; void FUN_00983360(); };
#pragma pack(pop)
struct Holder { char pad0[4]; Value* value; char pad8[0x10]; void* source; };
int __fastcall FUN_00930D10(char* object);
unsigned int __cdecl FUN_00931890(int value);
// Stores a random-like uint scaled to [0,1] as a double into a tagged value.
// FUNCTION: 0x00931990
void FUN_00931990(Holder* self) {
    unsigned int n = FUN_00931890(FUN_00930D10((char*)self->source));
    double d = (double)n / 4294967295.0;
    Value* v = self->value;
    if (v->kind >= 5) v->FUN_00983360();
    v->kind = 3;
    v->value = d;
}
