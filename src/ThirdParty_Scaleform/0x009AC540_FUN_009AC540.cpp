struct State;
struct GASValue {
    unsigned char type; unsigned char b1, b2, b3; int pad1, pad2, pad3;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00980E50(GASValue*);
    void FUN_00983360();
};
void __fastcall FUN_00980BF0(State*);
struct GASObject { void vfunction13(void*, void*, GASValue*, void*); };
// Copies a value and invokes the embedded object's operation.
// FUNCTION: 0x009AC540
bool __fastcall FUN_009AC540(char* self, void*, int* context, GASValue* value)
{
    GASValue local;
    ((GASValue*)(self + 0x34))->FUN_00980E50(value->FUN_00983020(&local, 0));
    FUN_00980BF0((State*)&local);
    *(unsigned char*)&value = 3;
    local.type = 10;
    ((GASObject*)(self + 0x10))->vfunction13(context, (char*)*context + 0x124, &local, &value);
    if (local.type >= 5) local.FUN_00983360();
    return true;
}

