struct State;
struct GASValue
{
    unsigned int type;
    int pad[3];
    GASValue *FUN_00983020(GASValue *, unsigned int);
    void FUN_00980E50(GASValue *);
    void FUN_00983360();
};
void __fastcall FUN_00980BF0(State *);
struct GASObject
{
    void vfunction13(void *, void *, GASValue *, void *);
};
// Copies a value and invokes the object operation with a temporary value.
// FUNCTION: 0x009BC470
bool __fastcall FUN_009BC470(char *self, void *, int **arg, GASValue *value)
{
    GASValue temp;
    ((GASValue *)(self + 0x40))->FUN_00980E50(value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State *)&temp);
    *(unsigned char *)&value = 3;
    *(unsigned char *)&temp.type = 10;
    ((GASObject *)(self + 0x10))->vfunction13(arg, (char *)*arg + 0x124, &temp, &value);
    if (*(unsigned char *)&temp.type >= 5)
        temp.FUN_00983360();
    return true;
}
