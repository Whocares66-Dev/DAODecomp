struct State;
void __fastcall FUN_00980BF0(State*);
struct GASValue {
    unsigned char type; unsigned char pad1; unsigned short pad2; int pad4, pad8, padC;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00980E50(GASValue*);
    void FUN_00983360();
};
struct GASObject { void vfunction13(void*, void*, GASValue*, void*); };
union Arg { GASValue* value; unsigned char type; };
// Copies a value and invokes the object operation with a temporary value.
// FUNCTION: 0x009200A0
bool __fastcall FUN_009200A0(char* self, void*, int** context, Arg arg)
{
    GASValue temp;
    ((GASValue*)(self + 0x3c))->FUN_00980E50(arg.value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    arg.type = 3;
    temp.type = 10;
    ((GASObject*)(self + 0x10))->vfunction13(context, (char*)*context + 0x124, &temp, &arg);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}



