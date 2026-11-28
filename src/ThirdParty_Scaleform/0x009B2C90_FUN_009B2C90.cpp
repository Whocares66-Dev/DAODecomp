#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    double number;
    int rest;
    double FUN_00983A20(void *);
    void FUN_00983360();
};
#pragma pack(pop)
struct FUN_00982E40
{
    int pad0[6];
    int unk18;
    void Run(const char *, int, int);
};
bool __fastcall FUN_00982E20(void *, void *, int);
typedef Value *(__thiscall *GetValue)(void *, Value *);
// Converts the wrapped value to a number and stores it in the result.
// FUNCTION: 0x009B2C90
void FUN_009B2C90(FUN_00982E40 *self)
{
    if (!((bool(__thiscall *)(void *, int))FUN_00982E20)(self, 9))
    {
        self->Run("Number", 0, 0);
        return;
    }
    void **p = (void **)self;
    void *object = p[2] ? (char *)p[2] - 16 : 0;
    Value temp;
    double number = ((GetValue *)(*(void **)object))[2](object, &temp)->FUN_00983A20(p[6]);
    Value *result = (Value *)p[1];
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->number = number;
    if (temp.type >= 5)
        temp.FUN_00983360();
}
